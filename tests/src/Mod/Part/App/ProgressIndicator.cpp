// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <chrono>
#include <functional>
#include <future>
#include <thread>

#include <Message_ProgressScope.hxx>

#include <Base/Sequencer.h>
#include <Mod/Part/App/ProgressIndicator.h>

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
