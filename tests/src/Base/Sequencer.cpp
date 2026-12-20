// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <functional>
#include <future>
#include <thread>
#include <vector>

#include <Base/Exception.h>
#include <Base/Sequencer.h>

namespace
{

// Runs a callback from within a progress update, like the GUI does when it handles
// events there.
class CallbackSequencer: public Base::SequencerBase
{
public:
    std::function<void()> onProgress;

protected:
    void nextStep(bool /*canAbort*/) override
    {
        onProgress();
    }

    void setProgress(size_t /*value*/) override
    {
        onProgress();
    }
};

// Counts with plain variables, which is correct only if a single thread at a time owns the
// progress. Also meant to be run with the thread sanitizer.
class CountingSequencer: public Base::SequencerBase
{
public:
    int started {0};
    int stopped {0};
    int steps {0};
    int overlaps {0};
    std::atomic<int> refreshes {0};

protected:
    void startStep() override
    {
        overlaps += (started == stopped) ? 0 : 1;
        ++started;
    }

    void stopStep() override
    {
        ++stopped;
    }

    void nextStep(bool /*canAbort*/) override
    {
        ++steps;
    }

    void refresh() override
    {
        ++refreshes;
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

// An event handler can wait for a thread that uses the sequencer, e.g. for an OCCT worker that asks
// whether the operation was canceled, or for the Python GIL.
TEST(Sequencer, otherThreadsCanUseSequencerDuringProgressUpdate)
{
    CallbackSequencer sequencer;
    Base::SequencerLauncher launcher("test", 100);

    int updates = 0;
    bool canceled = true;
    std::future<void> worker;
    auto status = std::future_status::deferred;
    sequencer.onProgress = [&] {
        ++updates;
        worker = std::async(std::launch::async, [&] {
            canceled = launcher.wasCanceled();
            Base::SequencerLauncher nested("nested", 10);
            nested.setText("nested");
            nested.next();
            nested.setProgress(5);
        });
        status = worker.wait_for(std::chrono::seconds(5));
    };

    launcher.setProgress(1);
    EXPECT_EQ(status, std::future_status::ready);
    worker.get();
    EXPECT_FALSE(canceled);

    status = std::future_status::deferred;
    launcher.next();
    EXPECT_EQ(status, std::future_status::ready);
    worker.get();

    EXPECT_EQ(updates, 2);
}

// E.g. an asynchronous recompute while the user does something in the GUI
TEST(Sequencer, launcherIsNestedWhileAnotherThreadOwnsProgress)
{
    CountingSequencer sequencer;
    std::promise<void> running;
    std::promise<void> finish;

    auto owner = std::async(std::launch::async, [&] {
        Base::SequencerLauncher launcher("owner", 10);
        launcher.next();
        running.set_value();
        finish.get_future().wait();
        launcher.next();
    });
    running.get_future().wait();

    {
        Base::SequencerLauncher nested("nested", 10);
        EXPECT_TRUE(nested.next());
        nested.setProgress(5);
        nested.stop();
    }
    EXPECT_TRUE(sequencer.isRunning());
    EXPECT_EQ(sequencer.refreshes, 1);

    finish.set_value();
    owner.get();

    EXPECT_FALSE(sequencer.isRunning());
    EXPECT_EQ(sequencer.started, 1);
    EXPECT_EQ(sequencer.stopped, 1);
    EXPECT_EQ(sequencer.steps, 2);
}

TEST(Sequencer, onlyOneThreadOwnsProgress)
{
    constexpr int threads = 4;
    constexpr int operations = 2000;
    CountingSequencer sequencer;

    std::atomic<bool> go {false};
    std::vector<std::thread> workers;
    for (int i = 0; i < threads; ++i) {
        workers.emplace_back([&] {
            while (!go) {
                std::this_thread::yield();
            }
            for (int j = 0; j < operations; ++j) {
                Base::SequencerLauncher launcher("stress", 2);
                launcher.next();
                launcher.setProgress(1);
                sequencer.isRunning();
                launcher.wasCanceled();
            }
        });
    }
    go = true;
    for (auto& worker : workers) {
        worker.join();
    }

    EXPECT_FALSE(sequencer.isRunning());
    EXPECT_GT(sequencer.started, 0);
    EXPECT_EQ(sequencer.started, sequencer.stopped);
    EXPECT_EQ(sequencer.started, sequencer.steps);
    EXPECT_EQ(sequencer.overlaps, 0);
}

TEST(Sequencer, failedStartDoesNotKeepSequencerRunning)
{
    ThrowingSequencer sequencer;
    EXPECT_THROW(Base::SequencerLauncher("test", 10), Base::RuntimeError);
    EXPECT_FALSE(sequencer.isRunning());
}

TEST(Sequencer, finishedIsSignaledOnceAfterOutermostOperation)
{
    Base::EmptySequencer sequencer;
    int finished = 0;
    bool running = true;
    fastsignals::scoped_connection connection = Base::SequencerBase::signalFinished().connect([&] {
        ++finished;
        running = sequencer.isRunning();
    });

    {
        Base::SequencerLauncher outer("outer", 10);
        {
            Base::SequencerLauncher nested("nested", 10);
        }
        EXPECT_EQ(finished, 0);
    }

    EXPECT_EQ(finished, 1);
    EXPECT_FALSE(running);
}

TEST(Sequencer, forceStopEndsOperationOfLeakedLauncher)
{
    Base::EmptySequencer sequencer;
    int finished = 0;
    fastsignals::scoped_connection connection = Base::SequencerBase::signalFinished().connect([&] {
        ++finished;
    });

    sequencer.forceStop();
    EXPECT_EQ(finished, 0);
    {
        Base::SequencerLauncher leaked("leaked", 10);
        sequencer.forceStop();
        EXPECT_FALSE(sequencer.isRunning());
        EXPECT_EQ(finished, 1);

        Base::SequencerLauncher next("next", 10);
        EXPECT_TRUE(sequencer.isRunning());
    }
    EXPECT_FALSE(sequencer.isRunning());
    EXPECT_EQ(finished, 2);
}
