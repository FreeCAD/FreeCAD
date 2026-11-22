// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <atomic>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include <Base/Sequencer.h>

// NOLINTBEGIN(cppcoreguidelines-*,readability-*)

namespace
{

class MockSequencer: public Base::SequencerBase
{
public:
    MockSequencer() = default;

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
    int nextCalls {0};
    int progressCalls {0};
    int nestedProgressCalls {0};
    int dispatchCalls {0};
    size_t lastProgress {0};
    std::string lastText;
    bool scheduleDispatch {false};
    std::function<void()> onDispatch;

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
        ++nextCalls;
        if (scheduleDispatch) {
            pending = true;
        }
    }

    void setProgress(size_t value) override
    {
        ++progressCalls;
        lastProgress = value;
        if (scheduleDispatch) {
            pending = true;
        }
    }

    void nestedProgress() override
    {
        ++nestedProgressCalls;
        if (scheduleDispatch) {
            pending = true;
        }
    }

    bool hasPendingActions() const override
    {
        return pending;
    }

    void dispatchPendingActions() override
    {
        pending = false;
        ++dispatchCalls;
        if (onDispatch) {
            onDispatch();
        }
    }

private:
    bool pending {false};
};

}  // namespace

TEST(Sequencer, NestedStopDoesNotStopOuterLauncher)
{
    MockSequencer seq;
    ASSERT_FALSE(seq.isRunning());

    {
        Base::SequencerLauncher outer("Outer", 10);
        EXPECT_TRUE(seq.isRunning());
        EXPECT_EQ(seq.startCalls, 1);
        EXPECT_EQ(seq.stopCalls, 0);

        {
            Base::SequencerLauncher inner("Inner", 100);
            EXPECT_TRUE(seq.isRunning());
            EXPECT_EQ(seq.startCalls, 1);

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

TEST(Sequencer, ExplicitTopStopClearsRunningAndDoesNotDoubleStop)
{
    MockSequencer seq;

    {
        Base::SequencerLauncher outer("Outer", 5);
        EXPECT_TRUE(seq.isRunning());
        EXPECT_EQ(seq.stopCalls, 0);

        outer.stop();
        EXPECT_FALSE(seq.isRunning());
        EXPECT_EQ(seq.stopCalls, 1);

        // Subsequent calls on a stopped launcher must be ignored
        outer.setText("After stop");
        outer.setProgress(3);
        EXPECT_EQ(seq.progressCalls, 0);
        EXPECT_EQ(seq.nestedProgressCalls, 0);
        EXPECT_EQ(seq.lastText, "Outer");
    }

    // Destructor must not stop a second time
    EXPECT_FALSE(seq.isRunning());
    EXPECT_EQ(seq.stopCalls, 1);
}

TEST(Sequencer, NestedProgressUsesNestedHookAndPreservesTextUpdates)
{
    MockSequencer seq;
    seq.scheduleDispatch = true;

    Base::SequencerLauncher outer("Outer", 5);
    outer.setProgress(2);
    EXPECT_EQ(seq.progressCalls, 1);
    EXPECT_EQ(seq.nestedProgressCalls, 0);
    EXPECT_EQ(seq.lastProgress, 2U);
    EXPECT_EQ(seq.dispatchCalls, 1);

    {
        Base::SequencerLauncher inner("Inner", 100);
        inner.setText("OCCT stage");
        EXPECT_EQ(seq.lastText, "OCCT stage");

        inner.setProgress(42);
        EXPECT_EQ(seq.progressCalls, 1);
        EXPECT_EQ(seq.lastProgress, 2U);
        EXPECT_EQ(seq.nestedProgressCalls, 1);
        EXPECT_EQ(seq.dispatchCalls, 2);
    }
}

TEST(Sequencer, DispatchPendingActionsRunsWithoutHoldingMutexOnNextAndSetProgress)
{
    MockSequencer seq;
    seq.scheduleDispatch = true;

    std::atomic<int> workerCompletions {0};
    seq.onDispatch = [&]() {
        // If SequencerP::mutex were still held during dispatchPendingActions(),
        // a worker thread calling mutex-guarded Sequencer methods and being joined
        // here would deadlock immediately.
        std::thread worker([&]() {
            EXPECT_TRUE(Base::Sequencer().isRunning());
            EXPECT_FALSE(Base::Sequencer().wasCanceled());
            Base::SequencerLauncher nested("Worker", 10);
            EXPECT_EQ(nested.numberOfSteps(), 10U);
            nested.setText("From worker");
            nested.stop();
            workerCompletions.fetch_add(1, std::memory_order_relaxed);
        });
        worker.join();
    };

    Base::SequencerLauncher outer("Outer", 10);

    // Verify next() releases mutex before dispatchPendingActions()
    outer.next(false);
    EXPECT_EQ(workerCompletions.load(std::memory_order_relaxed), 1);

    // Verify top-level setProgress() releases mutex before dispatchPendingActions()
    outer.setProgress(5);
    EXPECT_EQ(workerCompletions.load(std::memory_order_relaxed), 2);

    // Verify nested setProgress() releases mutex before dispatchPendingActions()
    {
        Base::SequencerLauncher inner("Inner", 100);
        inner.setProgress(50);
        EXPECT_EQ(workerCompletions.load(std::memory_order_relaxed), 3);
    }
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
            ready.fetch_add(1, std::memory_order_release);
            size_t iter = 0;
            while (!outer.wasCanceled()) {
                (void)Base::Sequencer().isRunning();
                outer.setText("Worker text");
                outer.setProgress(iter++ % 100);
            }
            sawCancel.fetch_add(1, std::memory_order_relaxed);
        });
    }

    while (ready.load(std::memory_order_acquire) < numWorkers) {
        std::this_thread::yield();
    }
    seq.cancel();

    for (auto& w : workers) {
        w.join();
    }

    EXPECT_TRUE(seq.wasCanceled());
    EXPECT_EQ(sawCancel.load(std::memory_order_relaxed), numWorkers);
    seq.clearCancel();
    EXPECT_FALSE(seq.wasCanceled());
}

// NOLINTEND(cppcoreguidelines-*,readability-*)
