// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <QCoreApplication>
#include <QEvent>

#include <App/Application.h>
#include <App/Document.h>
#include <Base/Interpreter.h>
#include <Base/Sequencer.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/Part/App/PreviewExtension.h>
#include <Mod/Part/Gui/PreviewUpdateScheduler.h>
#include <src/App/InitApplication.h>

// PROPERTY_HEADER_WITH_OVERRIDE requires the namespace to match the source directory.
namespace Part
{

class PreviewSchedulerTestFeature: public Part::Feature, public Part::PreviewExtension
{
    PROPERTY_HEADER_WITH_OVERRIDE(Part::PreviewSchedulerTestFeature);

public:
    PreviewSchedulerTestFeature()
    {
        Part::PreviewExtension::initExtension(this);
    }

    int previews {0};
    bool staysStale {false};

protected:
    App::DocumentObjectExecReturn* recomputePreview() override
    {
        ++previews;
        if (staysStale) {
            invalidatePreview();
        }
        return App::DocumentObject::StdReturn;
    }
};

PROPERTY_SOURCE(Part::PreviewSchedulerTestFeature, Part::Feature)

}  // namespace Part

namespace
{

// Handles events in a progress update, like the GUI does.
class EventSequencer: public Base::SequencerBase
{
protected:
    void setProgress(size_t /*value*/) override
    {
        QCoreApplication::processEvents();
    }
};

// Counts the queued calls that are delivered to an object.
class QueuedCallCounter: public QObject
{
public:
    int calls {0};

protected:
    bool eventFilter(QObject* /*receiver*/, QEvent* event) override
    {
        if (event->type() == QEvent::MetaCall) {
            ++calls;
        }
        return false;
    }
};

}  // namespace

class PreviewUpdateSchedulerTest: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        static int argc = 1;
        static char name[] = "Part_tests_run";
        static char* argv[] = {name, nullptr};
        if (!QCoreApplication::instance()) {
            new QCoreApplication(argc, argv);  // has to outlive all tests
        }
        tests::initApplication();
        Base::Interpreter().runString("import Part");
        Part::PreviewSchedulerTestFeature::init();
    }

    void SetUp() override
    {
        docName = App::GetApplication().getUniqueDocumentName("test");
        auto* doc = App::GetApplication().newDocument(docName.c_str(), "testUser");
        feature = doc->addObject<Part::PreviewSchedulerTestFeature>("Feature");
        feature->invalidatePreview();
    }

    void TearDown() override
    {
        App::GetApplication().closeDocument(docName.c_str());
    }

    std::string docName;
    Part::PreviewSchedulerTestFeature* feature {};
    PartGui::QtPreviewUpdateScheduler scheduler;
};

TEST_F(PreviewUpdateSchedulerTest, requestsAreCollapsed)
{
    QueuedCallCounter counter;
    scheduler.installEventFilter(&counter);
    // a fresh preview would hide a second update
    feature->staysStale = true;

    scheduler.schedulePreviewRecompute(feature);
    scheduler.schedulePreviewRecompute(feature);
    EXPECT_EQ(feature->previews, 0);

    QCoreApplication::processEvents();
    EXPECT_EQ(feature->previews, 1);
    EXPECT_EQ(counter.calls, 1);
}

TEST_F(PreviewUpdateSchedulerTest, previewWaitsForEndOfDocumentRecompute)
{
    auto* doc = feature->getDocument();
    doc->setStatus(App::Document::Recomputing, true);
    scheduler.schedulePreviewRecompute(feature);
    QCoreApplication::processEvents();
    EXPECT_EQ(feature->previews, 0);

    // a request made while another one is pending
    scheduler.schedulePreviewRecompute(feature);
    QCoreApplication::processEvents();
    EXPECT_EQ(feature->previews, 0);

    doc->setStatus(App::Document::Recomputing, false);
    doc->signalBecameStable(*doc);
    EXPECT_EQ(feature->previews, 0);

    QCoreApplication::processEvents();
    EXPECT_EQ(feature->previews, 1);
}

TEST_F(PreviewUpdateSchedulerTest, previewWaitsForEndOfRunningOperation)
{
    EventSequencer sequencer;
    scheduler.schedulePreviewRecompute(feature);
    {
        Base::SequencerLauncher operation("operation", 100);
        operation.setProgress(1);
        EXPECT_EQ(feature->previews, 0);

        // a request made while another one is pending
        scheduler.schedulePreviewRecompute(feature);
        operation.setProgress(2);
        EXPECT_EQ(feature->previews, 0);
    }
    EXPECT_EQ(feature->previews, 0);

    QCoreApplication::processEvents();
    EXPECT_EQ(feature->previews, 1);

    // the scheduler has to accept requests again
    feature->invalidatePreview();
    scheduler.schedulePreviewRecompute(feature);
    QCoreApplication::processEvents();
    EXPECT_EQ(feature->previews, 2);
}
