// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <chrono>
#include <functional>
#include <future>
#include <thread>

#include <BRep_Builder.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <Message_ProgressScope.hxx>
#include <TopoDS_Compound.hxx>

#include <Base/Sequencer.h>
#include <Mod/Part/App/FCBRepAlgoAPI_Cut.h>
#include <Mod/Part/App/ProgressIndicator.h>
#include <Mod/Part/App/TopoShape.h>

namespace
{

// Runs a callback from within a progress update, like the GUI does when it handles
// events there.
class CallbackSequencer: public Base::SequencerBase
{
public:
    std::function<void()> onProgress;
    int refreshes {0};

protected:
    void setProgress(size_t /*value*/) override
    {
        onProgress();
    }

    // called instead of setProgress() for a nested operation
    void refresh() override
    {
        ++refreshes;
    }
};

class CancelableSequencer: public Base::SequencerBase
{
public:
    using Base::SequencerBase::tryToCancel;
};

class PositionCounter: public Message_ProgressIndicator
{
public:
    int intermediate {0};

protected:
    void Show(const Message_ProgressScope& /*scope*/, const Standard_Boolean /*force*/) override
    {
        const double position = GetPosition();
        intermediate += position > 0.01 && position < 0.99;
    }
};

TopoDS_Shape makeBox(double x, double size)
{
    return BRepPrimAPI_MakeBox(gp_Pnt(x, 0, 0), size, size, size).Shape();
}

}  // namespace

// An operation started while events are handled in a progress update waits for its OCCT
// worker threads, so these must not wait for the progress update in turn.
TEST(ProgressIndicator, workerThreadDoesNotWaitForProgressUpdate)
{
    CallbackSequencer sequencer;
    Base::SequencerLauncher operation("operation", 100);

    Handle(Part::ProgressIndicator) nested = new Part::ProgressIndicator();
    Message_ProgressScope scope(nested->Start(), "nested", 10);
    // the indicator does not report the progress of short operations
    std::this_thread::sleep_for(std::chrono::milliseconds(2100));

    std::future<void> worker;
    auto status = std::future_status::deferred;
    sequencer.onProgress = [&] {
        worker = std::async(std::launch::async, [&] { nested->Show(scope, Standard_False); });
        status = worker.wait_for(std::chrono::seconds(5));
    };
    operation.setProgress(1);

    EXPECT_EQ(status, std::future_status::ready);
    worker.get();
    EXPECT_EQ(sequencer.refreshes, 0);

    // The same call from the indicator's own thread is forwarded. Otherwise it was too early for
    // any update, and the worker has returned for that reason.
    nested->Show(scope, Standard_False);
    EXPECT_EQ(sequencer.refreshes, 1);
}

TEST(ProgressIndicator, abortedOperationsThrow)
{
    const Part::TopoShape box(makeBox(0, 10));
    const Part::TopoShape tool(makeBox(5, 3));
    const auto faces = box.getSubTopoShapes(TopAbs_FACE);

    const std::vector<std::function<void()>> operations {
        [&] { Part::TopoShape().makeElementCut({box, tool}); },
        [&] { Part::TopoShape().makeElementDefeaturing(box, {faces[0]}); },
        [&] {
            std::vector<std::vector<Part::TopoShape>> modified;
            Part::TopoShape().makeElementGeneralFuse({box, tool}, modified);
        },
        [&] {
            Part::TopoShape().makeElementOffset(box, 1.0, 1e-7, false, false, 0, Part::JoinType::arc);
        },
        [&] {
            Part::TopoShape()
                .makeElementThickSolid(box, {faces[0]}, 1.0, 1e-7, false, false, 0, Part::JoinType::arc);
        },
        [&] { box.makeOffsetShape(1.0, 1e-7); },
        [&] {
            TopTools_ListOfShape removed;
            removed.Append(faces[0].getShape());
            box.makeThickSolid(removed, 1.0, 1e-7);
        },
    };

    CancelableSequencer sequencer;
    for (const auto& operation : operations) {
        Base::SequencerLauncher launcher("operation", 100);
        sequencer.tryToCancel();
        EXPECT_THROW(operation(), Part::OperationAborted);
    }
}

// The operation gets a range that tells it about the cancel request, not an empty one
TEST(ProgressIndicator, abortableOperationSeesCancelRequest)
{
    CancelableSequencer sequencer;
    Base::SequencerLauncher launcher("operation", 100);
    bool wasCanceled = true;

    Part::runAbortable([&](const Message_ProgressRange& range) { wasCanceled = range.UserBreak(); });
    EXPECT_FALSE(wasCanceled);

    sequencer.tryToCancel();
    EXPECT_THROW(
        Part::runAbortable([&](const Message_ProgressRange& range) {
            wasCanceled = range.UserBreak();
        }),
        Part::OperationAborted
    );
    EXPECT_TRUE(wasCanceled);
}

TEST(ProgressIndicator, failureIsNotReportedAsAbort)
{
    EXPECT_THROW(
        Part::runAbortable([](const Message_ProgressRange&) { throw Standard_Failure("failed"); }),
        Standard_Failure
    );
}

TEST(ProgressIndicator, cutWithCompoundReportsProgress)
{
    TopoDS_Compound compound;
    BRep_Builder builder;
    builder.MakeCompound(compound);
    builder.Add(compound, makeBox(0, 2));
    builder.Add(compound, makeBox(5, 2));

    const std::vector<std::pair<TopoDS_Shape, TopoDS_Shape>> inputs {
        {makeBox(0, 10), compound},
        {compound, makeBox(1, 5)},
    };
    for (const auto& [argument, tool] : inputs) {
        FCBRepAlgoAPI_Cut cut;
        TopTools_ListOfShape arguments;
        TopTools_ListOfShape tools;
        arguments.Append(argument);
        tools.Append(tool);
        cut.SetArguments(arguments);
        cut.SetTools(tools);

        Handle(PositionCounter) progress = new PositionCounter();
        cut.Build(progress->Start());
        EXPECT_TRUE(cut.IsDone());
        EXPECT_GT(progress->intermediate, 0);
    }
}
