// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <FCConfig.h>
#include <Mod/Part/App/OcctFaultGuard.h>

#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
# include <array>
# include <csignal>
# include <cstdlib>
# include <stdexcept>
# include <Standard_Failure.hxx>

namespace
{
// Reached only if a guard failed to take over; returning would re-run the faulting instruction forever
void testHandler(int, siginfo_t*, void*)
{
    std::_Exit(EXIT_FAILURE);
}

class OcctFaultGuardTest: public ::testing::Test
{
protected:
    static constexpr auto signals = std::to_array({SIGFPE, SIGSEGV});
    std::array<struct sigaction, signals.size()> original {};
    std::array<struct sigaction, signals.size()> expected {};
    std::array<bool, signals.size()> saved {};

    void SetUp() override
    {
        for (std::size_t i = 0; i < signals.size(); ++i) {
            ASSERT_EQ(sigaction(signals[i], nullptr, &original[i]), 0);
            saved[i] = true;
            struct sigaction action {};
            action.sa_sigaction = testHandler;
            action.sa_flags = SA_SIGINFO | SA_RESTART;
            sigemptyset(&action.sa_mask);
            sigaddset(&action.sa_mask, SIGUSR1);
            ASSERT_EQ(sigaction(signals[i], &action, nullptr), 0);
            ASSERT_EQ(sigaction(signals[i], nullptr, &expected[i]), 0);
        }
    }

    void TearDown() override
    {
        for (std::size_t i = 0; i < signals.size(); ++i) {
            if (saved[i]) {
                EXPECT_EQ(sigaction(signals[i], &original[i], nullptr), 0);
            }
        }
    }

    void checkRestored()
    {
        for (std::size_t i = 0; i < signals.size(); ++i) {
            struct sigaction action {};
            ASSERT_EQ(sigaction(signals[i], nullptr, &action), 0);
            EXPECT_EQ(action.sa_sigaction, expected[i].sa_sigaction);
            EXPECT_EQ(action.sa_flags, expected[i].sa_flags);
            for (int sig = 1; sig < NSIG; ++sig) {
                EXPECT_EQ(sigismember(&action.sa_mask, sig), sigismember(&expected[i].sa_mask, sig));
            }
        }
    }
};

TEST_F(OcctFaultGuardTest, restoresHandlersFlagsAndMasksAfterNestedAndRepeatedScopes)
{
    for (int iteration = 0; iteration < 2; ++iteration) {
        {
            Part::OcctFaultGuard outer;
            {
                Part::OcctFaultGuard inner;
            }
            struct sigaction action {};
            ASSERT_EQ(sigaction(SIGFPE, nullptr, &action), 0);
            EXPECT_NE(action.sa_sigaction, testHandler);
        }
        checkRestored();
    }
}

TEST_F(OcctFaultGuardTest, restoresHandlersDuringExceptionUnwinding)
{
    EXPECT_THROW(
        {
            Part::OcctFaultGuard guard;
            throw std::runtime_error("Operation failed");
        },
        std::runtime_error
    );
    checkRestored();
}

TEST_F(OcctFaultGuardTest, runConvertsSegmentationFaultIntoCatchableException)
{
    // Volatile so the compiler cannot prove the dereference is null and emit a trap instead
    int* volatile nullPointer = nullptr;
    EXPECT_THROW(Part::OcctFaultGuard::run([&] { *nullPointer = 1; }), Standard_Failure);
    checkRestored();
}

TEST_F(OcctFaultGuardTest, runPassesThroughOrdinaryExceptions)
{
    EXPECT_THROW(
        Part::OcctFaultGuard::run([] { throw std::runtime_error("Operation failed"); }),
        std::runtime_error
    );
    checkRestored();
}

TEST_F(OcctFaultGuardTest, runConvertsSegmentationFaultInsideNestedRun)
{
    int* volatile nullPointer = nullptr;
    bool outerResumed = false;
    Part::OcctFaultGuard::run([&] {
        EXPECT_THROW(Part::OcctFaultGuard::run([&] { *nullPointer = 1; }), Standard_Failure);
        outerResumed = true;
    });
    EXPECT_TRUE(outerResumed);
    checkRestored();
}
}  // namespace
#endif
