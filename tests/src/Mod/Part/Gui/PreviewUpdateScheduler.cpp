// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileNotice: Part of the FreeCAD project.

/***************************************************************************
 *   Copyright (c) 2026 Chris Jones github.com/ipatch                      *
 *   Coauthor with claude code opus v5.5
 *                                                                         *
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU Library General Public License (LGPL)   *
 *   as published by the Free Software Foundation; either version 2 of     *
 *   the License, or (at your option) any later version.                   *
 *   for detail see the LICENCE text file.                                 *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful,            *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with FreeCAD; if not, write to the Free Software        *
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
 *   USA                                                                   *
 *                                                                         *
 ***************************************************************************/

#include <gtest/gtest.h>

#include <array>
#include <chrono>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QThread>

#include <src/App/InitApplication.h>
#include <App/Document.h>
#include <Base/Interpreter.h>
#include <Base/Sequencer.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/Part/App/PreviewExtension.h>
#include <Mod/Part/Gui/PreviewUpdateScheduler.h>

/// Feature carrying the preview extension, counting preview recomputes so the
/// scheduler's timing can be observed.
///
/// PROPERTY_HEADER_WITH_OVERRIDE requires the namespace to match the source
/// directory, so this reopens Part rather than using an anonymous or test-local one.
namespace Part
{

class PreviewSchedulerTestFeature: public Part::Feature, public Part::PreviewExtension
{
    PROPERTY_HEADER_WITH_OVERRIDE(Part::PreviewSchedulerTestFeature);

public:
    PreviewSchedulerTestFeature()
    {
        // Required for a statically-inherited extension: without it getExtendedObject()
        // does not resolve and the scheduler cannot find the extension.
        Part::PreviewExtension::initExtension(this);
    }

    int recomputePreviewCalls {0};

protected:
    App::DocumentObjectExecReturn* recomputePreview() override
    {
        ++recomputePreviewCalls;
        return App::DocumentObject::StdReturn;
    }
};

PROPERTY_SOURCE(Part::PreviewSchedulerTestFeature, Part::Feature)

}  // namespace Part

using Part::PreviewSchedulerTestFeature;

namespace
{

/// Sequencer that runs the Qt event loop when progress is reported, as Gui::SequencerBar
/// does while a long operation such as an OCC boolean is running. Registering it makes it
/// the active sequencer until it is destroyed.
class EventPumpingSequencer: public Base::SequencerBase
{
public:
    int pumps {0};

protected:
    void setProgress(size_t /*value*/) override
    {
        ++pumps;
        QCoreApplication::processEvents();
    }
};

/// Runs the event loop, timers included, until \a done returns true or \a timeout elapses.
template<typename Predicate>
bool processEventsUntil(Predicate done, std::chrono::milliseconds timeout = std::chrono::seconds(5))
{
    QElapsedTimer elapsed;
    elapsed.start();
    while (!done() && !elapsed.hasExpired(timeout.count())) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
        QThread::msleep(5);
    }
    return done();
}

}  // namespace

class PreviewUpdateSchedulerTest: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        // The scheduler defers its work through queued Qt calls, which need an application.
        if (!QCoreApplication::instance()) {
            static int argc = 1;
            static auto appName = std::to_array("Part_tests_run");
            static std::array<char*, 2> argv {appName.data(), nullptr};
            new QCoreApplication(argc, argv.data());  // intentionally never deleted: must outlive
                                                      // every test
        }
        tests::initApplication();
        // registers Part::Feature, the parent type init() below resolves
        Base::Interpreter().runString("import Part");
        PreviewSchedulerTestFeature::init();
    }

    void SetUp() override
    {
        _docName = App::GetApplication().getUniqueDocumentName("previewschedulertest");
        _doc = App::GetApplication().newDocument(_docName.c_str(), "testUser");
        _feature = _doc->addObject<PreviewSchedulerTestFeature>("Feature");
        _feature->invalidatePreview();
    }

    void TearDown() override
    {
        // Deliver anything still queued while the document exists.
        QCoreApplication::processEvents();
        App::GetApplication().closeDocument(_docName.c_str());
    }

    PreviewSchedulerTestFeature* getFeature() const
    {
        return _feature;
    }

private:
    std::string _docName;
    App::Document* _doc = nullptr;
    PreviewSchedulerTestFeature* _feature = nullptr;
};

TEST_F(PreviewUpdateSchedulerTest, scheduledPreviewIsComputedOnceWhenEventsAreProcessed)
{
    PartGui::QtPreviewUpdateScheduler scheduler;
    auto* feature = getFeature();

    scheduler.schedulePreviewRecompute(feature);
    scheduler.schedulePreviewRecompute(feature);

    // Nothing runs until control returns to the event loop.
    EXPECT_EQ(feature->recomputePreviewCalls, 0);

    QCoreApplication::processEvents();

    EXPECT_EQ(feature->recomputePreviewCalls, 1);
    EXPECT_TRUE(feature->isPreviewFresh());
}

// Regression test for issue #34510: a progress update during a recompute runs the event loop,
// which delivered the queued flush and started a preview boolean in the middle of the running
// operation. OCC worker threads of that nested boolean then blocked on the sequencer mutex the
// progress update was holding, freezing FreeCAD.
TEST_F(PreviewUpdateSchedulerTest, previewIsNotComputedWhileProgressOperationIsRunning)
{
    PartGui::QtPreviewUpdateScheduler scheduler;
    EventPumpingSequencer sequencer;
    auto* feature = getFeature();

    scheduler.schedulePreviewRecompute(feature);

    {
        Base::SequencerLauncher operation("Long operation", 100);
        operation.setProgress(50);

        ASSERT_GT(sequencer.pumps, 0) << "progress update did not reach the test sequencer";
        EXPECT_EQ(feature->recomputePreviewCalls, 0)
            << "preview was computed from inside a running progress operation";
        EXPECT_FALSE(feature->isPreviewFresh());
    }

    // Once the operation has finished the deferred preview must still be computed.
    EXPECT_TRUE(processEventsUntil([feature] { return feature->recomputePreviewCalls > 0; }))
        << "deferred preview was never computed";

    EXPECT_EQ(feature->recomputePreviewCalls, 1);
    EXPECT_TRUE(feature->isPreviewFresh());
}
