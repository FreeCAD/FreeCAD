// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <functional>
#include <future>
#include <string>
#include <thread>
#include <vector>

#include <Base/Exception.h>
#include <Base/Sequencer.h>

// NOLINTBEGIN(cppcoreguidelines-*,readability-*)

namespace
{

// A sequencer that records the calls into its virtual methods.  Constructing it
// makes it the active sequencer (SequencerBase::Instance()).
class MockSequencer: public Base::SequencerBase
{
public:
    void cancel()
    {
        tryToCancel();
    }
    void clearCancel()
    {
        rejectCancel();
    }

    int startCalls {0};
    int stopCalls {0};
    int progressCalls {0};
    int refreshCalls {0};
    std::string lastText;

    // Called from nextStep(), i.e. while the sequencer mutex is held, like
    // the GUI sequencers that call processEvents() there.
    std::function<void()> onNextStep;

protected:
    void setText(const char* pszTxt) override
    {
        lastText = pszTxt ? pszTxt : "";
    }
    void startStep() override
    {
        ++startCalls;
    }
    void stopStep() override
    {
        ++stopCalls;
    }
    void nextStep(bool /*canAbort*/) override
    {
        if (onNextStep) {
            onNextStep();
        }
    }
    void setProgress(size_t /*value*/) override
    {
        ++progressCalls;
    }
    void refresh() override
    {
        ++refreshCalls;
    }
};

class ThrowingSequencer: public Base::SequencerBase
{
protected:
    void startStep() override
    {
        throw Base::RuntimeError("start failed");
    }
};

}  // namespace

// Regression test for the deadlock in
// https://github.com/FreeCAD/FreeCAD/issues/31457 in which the main thread is
// inside nextStep() (processEvents()) and waits for worker threads that query
// the sequencer.
TEST(Sequencer, WorkerDoesNotBlockWhileMainThreadIsInsideNextStep)
{
    using namespace std::chrono_literals;

    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);

    std::future<void> worker;
    bool finishedInTime = false;
    seq.onNextStep = [&]() {
        // Simulates a recompute started from processEvents() that waits for
        // OCC worker threads.
        worker = std::async(std::launch::async, [&]() {
            outer.wasCanceled();
            Base::Sequencer().isRunning();
            Base::Sequencer().isLocked();
            Base::SequencerLauncher nested("Nested", 100);
            nested.setText("Nested");
            nested.setProgress(50);
            nested.next();
            nested.wasCanceled();
            nested.stop();
        });
        // Use a timeout instead of waiting indefinitely so that a regression
        // fails the test instead of hanging it.
        finishedInTime = worker.wait_for(5s) == std::future_status::ready;
    };

    outer.next();
    seq.onNextStep = nullptr;
    // When the worker has timed out it continues once the mutex is released.
    worker.wait();

    EXPECT_TRUE(finishedInTime);
}

// A worker that drives the top launcher with a step that cannot be aborted
// drops the pending cancel request.  This must not block while the main thread
// is inside nextStep().
TEST(Sequencer, WorkerNextWithoutAbortDoesNotBlockWhileMainThreadIsInsideNextStep)
{
    using namespace std::chrono_literals;

    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);

    std::future<void> worker;
    bool finishedInTime = false;
    seq.onNextStep = [&]() {
        worker = std::async(std::launch::async, [&]() { outer.next(false); });
        finishedInTime = worker.wait_for(5s) == std::future_status::ready;
    };

    outer.next();
    seq.onNextStep = nullptr;
    worker.wait();

    EXPECT_TRUE(finishedInTime);
}

TEST(Sequencer, NestedSetTextDoesNotChangeText)
{
    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);
    EXPECT_EQ(seq.lastText, "Outer");

    Base::SequencerLauncher inner("Inner", 100);
    EXPECT_EQ(seq.lastText, "Outer");

    inner.setText("Inner text");
    EXPECT_EQ(seq.lastText, "Outer");

    outer.setText("Outer text");
    EXPECT_EQ(seq.lastText, "Outer text");
}

TEST(Sequencer, NestedSetProgressOnlyRefreshes)
{
    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);
    Base::SequencerLauncher inner("Inner", 100);

    inner.setProgress(50);
    EXPECT_EQ(seq.progressCalls, 0);
    EXPECT_EQ(seq.refreshCalls, 1);

    outer.setProgress(5);
    EXPECT_EQ(seq.progressCalls, 1);
    EXPECT_EQ(seq.refreshCalls, 1);
}

TEST(Sequencer, NextWithoutAbortDropsCancelRequest)
{
    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);

    seq.cancel();
    outer.next(true);
    EXPECT_TRUE(outer.wasCanceled());

    outer.next(false);
    EXPECT_FALSE(outer.wasCanceled());
}

TEST(Sequencer, NestedStopDoesNotStopOuterLauncher)
{
    MockSequencer seq;
    ASSERT_FALSE(seq.isRunning());

    {
        Base::SequencerLauncher outer("Outer", 10);
        EXPECT_TRUE(seq.isRunning());
        EXPECT_EQ(seq.startCalls, 1);

        {
            Base::SequencerLauncher inner("Inner", 100);
            EXPECT_EQ(seq.startCalls, 1);  // nested launchers do not start

            inner.stop();
            EXPECT_TRUE(seq.isRunning());
            EXPECT_EQ(seq.stopCalls, 0);
        }

        EXPECT_TRUE(seq.isRunning());
        EXPECT_EQ(seq.stopCalls, 0);
    }

    EXPECT_FALSE(seq.isRunning());
    EXPECT_EQ(seq.stopCalls, 1);
}

TEST(Sequencer, ConcurrentCancellationAndProgressQueries)
{
    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 100);

    constexpr int numWorkers = 4;
    std::atomic<int> ready {0};
    std::atomic<int> sawCancel {0};
    std::vector<std::thread> workers;
    workers.reserve(numWorkers);

    for (int i = 0; i < numWorkers; ++i) {
        workers.emplace_back([&]() {
            ready.fetch_add(1);
            size_t iter = 0;
            while (!outer.wasCanceled()) {
                (void)Base::Sequencer().isRunning();
                // setText() and setProgress() may skip the update but must not block.
                outer.setText("Worker text");
                outer.setProgress(iter++ % 100);
            }
            sawCancel.fetch_add(1);
        });
    }

    while (ready.load() < numWorkers) {
        std::this_thread::yield();
    }
    seq.cancel();

    for (auto& w : workers) {
        w.join();
    }

    EXPECT_TRUE(seq.wasCanceled());
    EXPECT_EQ(sawCancel.load(), numWorkers);
    seq.clearCancel();
    EXPECT_FALSE(seq.wasCanceled());
}

// A launcher whose start() throws, is never destroyed so it must not remain
// the top launcher.  Otherwise the sequencer would be running forever.
TEST(Sequencer, FailedStartDoesNotKeepSequencerRunning)
{
    {
        ThrowingSequencer seq;
        EXPECT_THROW(Base::SequencerLauncher("Failing", 10), Base::RuntimeError);
        EXPECT_FALSE(seq.isRunning());
    }

    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);
    EXPECT_EQ(seq.startCalls, 1);
}

TEST(Sequencer, CancellationPropagatesFromTopToNestedLauncher)
{
    MockSequencer seq;
    Base::SequencerLauncher outer("Outer", 10);
    Base::SequencerLauncher inner("Inner", 100);  // nested no-op
    EXPECT_FALSE(inner.wasCanceled());

    seq.cancel();

    EXPECT_TRUE(outer.wasCanceled());
    EXPECT_TRUE(inner.wasCanceled());
}

// NOLINTEND(cppcoreguidelines-*,readability-*)
