// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2025 Werner Mayer <wmayer[at]users.sourceforge.net>     *
 *                                                                         *
 *   This file is part of FreeCAD.                                         *
 *                                                                         *
 *   FreeCAD is free software: you can redistribute it and/or modify it    *
 *   under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1 of the  *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful, but        *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
 *   Lesser General Public License for more details.                       *
 *                                                                         *
 *   You should have received a copy of the GNU Lesser General Public      *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#include "OcctFaultGuard.h"
#include <FCConfig.h>
#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
// Signal handlers longjmp to the innermost Standard_ErrorHandler, which rethrows from normal code;
// throwing straight out of a signal handler cannot be caught on macOS arm64.
# ifdef _Standard_ErrorHandler_HeaderFile
#  error "Standard_ErrorHandler.hxx included before OCC_CONVERT_SIGNALS is defined"
# endif
# ifndef OCC_CONVERT_SIGNALS
#  define OCC_CONVERT_SIGNALS
# endif
# ifdef FC_OS_MACOSX
// macOS libunwind provides _Unwind_Backtrace without _GNU_SOURCE
#  define BOOST_STACKTRACE_GNU_SOURCE_NOT_REQUIRED
# endif
# include <array>
# include <csetjmp>
# include <boost/stacktrace.hpp>
# include <stdexcept>
# include <iostream>
# include <csignal>
# include <OSD.hxx>
# include <OSD_WhoAmI.hxx>
# include <OSD_SIGHUP.hxx>
# include <OSD_SIGINT.hxx>
# include <OSD_SIGQUIT.hxx>
# include <OSD_SIGILL.hxx>
# include <OSD_SIGKILL.hxx>
# include <OSD_SIGBUS.hxx>
# include <OSD_SIGSEGV.hxx>
# include <OSD_SIGSYS.hxx>
# include <Standard.hxx>
# include <Standard_NumericError.hxx>
# include <Standard_ErrorHandler.hxx>
# include <Standard_Assert.hxx>
# include <Standard_Version.hxx>
// OCCT 8 removed NewInstance/Jump in favor of Standard_ErrorHandler::Abort
# if OCC_VERSION_HEX >= 0x080000
#  define OSD_SIGNAL_JUMP(Type, msg) Standard_ErrorHandler::Abort(Type(msg))
# else
#  define OSD_SIGNAL_JUMP(Type, msg) Type::NewInstance(msg)->Jump()
# endif
#endif

using namespace Part;

#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
// Without a handler Abort would exit(1); throwing lets TBB forward a worker fault to the caller
template<class Failure>
[[noreturn]] static void raiseFromSignal(const char* message)
{
    if (Standard_ErrorHandler::IsInTryBlock()) {
        OSD_SIGNAL_JUMP(Failure, message);
    }
    throw Failure(message);
}
#endif

// NOLINTBEGIN(concurrency-mt-unsafe, cppcoreguidelines-pro-type-member-init)
#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
// SIGSEGV must be last because it uses a different handler.
constexpr static auto aSignalTypes = std::to_array(
    {SIGFPE,
     SIGHUP,
     SIGINT,
     SIGQUIT,
     SIGILL,
     SIGBUS,
# ifdef SIGSYS
     SIGSYS,
# endif
     SIGSEGV}
);
static std::array<struct sigaction, aSignalTypes.size()> aPreviousActions {};  // NOLINT

static void SegvHandler(const int theSignal, siginfo_t* theSigInfo, const Standard_Address /*theContext*/)
{
    std::cerr << "\nStacktrace:" << std::endl;
    std::cerr << "SIGSEGV signal raised: " << theSignal << std::endl;
    std::cerr << boost::stacktrace::stacktrace() << std::endl;
    std::cerr << "\n" << std::endl;
    if (theSigInfo != nullptr) {
        sigset_t set;
        sigemptyset(&set);
        sigaddset(&set, SIGSEGV);
        sigprocmask(SIG_UNBLOCK, &set, nullptr);
        raiseFromSignal<OSD_SIGSEGV>("SIGSEGV 'segmentation violation' detected.");
    }
    exit(SIGSEGV);
}

static void throw_exc(const int theSignal, siginfo_t* /*theSigInfo*/, const Standard_Address /*theContext*/)
{
    struct sigaction oldact;
    struct sigaction act;
    // re-install the signal
    if (!sigaction(theSignal, nullptr, &oldact)) {
        if (sigaction(theSignal, &oldact, &act)) {
            perror("sigaction");
        }
    }
    else {
        perror("sigaction");
    }

    sigset_t set;
    sigemptyset(&set);
    switch (theSignal) {
        case SIGHUP:
            raiseFromSignal<OSD_SIGHUP>("SIGHUP 'hangup' detected.");
            exit(SIGHUP);
            break;
        case SIGINT:
            // For safe handling of Control-C as stop event, arm a variable but do not
            // generate longjump (we are out of context anyway)
            raiseFromSignal<OSD_SIGINT>("SIGINT 'interrupt' detected.");
            exit(SIGINT);
            break;
        case SIGQUIT:
            raiseFromSignal<OSD_SIGQUIT>("SIGQUIT 'quit' detected.");
            exit(SIGQUIT);
            break;
        case SIGILL:
            raiseFromSignal<OSD_SIGILL>("SIGILL 'illegal instruction' detected.");
            exit(SIGILL);
            break;
        case SIGKILL:
            raiseFromSignal<OSD_SIGKILL>("SIGKILL 'kill' detected.");
            exit(SIGKILL);
            break;
        case SIGBUS:
            sigaddset(&set, SIGBUS);
            sigprocmask(SIG_UNBLOCK, &set, nullptr);
            raiseFromSignal<OSD_SIGBUS>("SIGBUS 'bus error' detected.");
            exit(SIGBUS);
            break;
        case SIGSEGV:
            raiseFromSignal<OSD_SIGSEGV>("SIGSEGV 'segmentation violation' detected.");
            exit(SIGSEGV);
            break;
# ifdef SIGSYS
        case SIGSYS:
            raiseFromSignal<OSD_SIGSYS>("SIGSYS 'bad argument to system call' detected.");
            exit(SIGSYS);
            break;
# endif
        case SIGFPE:
            sigaddset(&set, SIGFPE);
            sigprocmask(SIG_UNBLOCK, &set, nullptr);
            OSD::SetFloatingSignal(Standard_True);
            raiseFromSignal<Standard_NumericError>("SIGFPE Arithmetic exception detected");
            break;
        default:
            break;
    }
}

static void setSignal(OSD_SignalMode theSignalMode)
{
    if (theSignalMode == OSD_SignalMode_AsIs) {
        return;  // nothing to be done with signal handlers
    }

    // Prepare signal descriptors
    struct sigaction anActSet {};
    sigemptyset(&anActSet.sa_mask);
# ifdef SA_RESTART
    anActSet.sa_flags = SA_RESTART;
# else
    anActSet.sa_flags = 0;
# endif
# ifdef SA_SIGINFO
    anActSet.sa_flags = anActSet.sa_flags | SA_SIGINFO;
    anActSet.sa_sigaction = throw_exc;
# else
    anActSet.sa_handler = throw_exc;
# endif
    for (std::size_t i = 0; i < aSignalTypes.size(); ++i) {
        const int aSignalType = aSignalTypes[i];
        struct sigaction& anActOld = aPreviousActions[i];
        // SIGSEGV has special handler
        if (aSignalType == SIGSEGV) {
# ifdef SA_SIGINFO
            anActSet.sa_sigaction = /*(void(*)(int, siginfo_t *, void*))*/ SegvHandler;
# else
            anActSet.sa_handler = /*(SIG_PFV)*/ SegvHandler;
# endif
        }

        // set handler according to specified mode and current handler
        int retcode = -1;
        if (theSignalMode == OSD_SignalMode_Set || theSignalMode == OSD_SignalMode_SetUnhandled) {
            retcode = sigaction(aSignalType, &anActSet, &anActOld);
        }
        else if (theSignalMode == OSD_SignalMode_Unset) {
            retcode = sigaction(aSignalType, &anActOld, nullptr);
        }
        if (theSignalMode == OSD_SignalMode_SetUnhandled && retcode == 0
            && anActOld.sa_handler != SIG_DFL) {
            struct sigaction anActOld2;
            sigemptyset(&anActOld2.sa_mask);
            retcode = sigaction(aSignalType, &anActOld, &anActOld2);
        }
        Standard_ASSERT(
            retcode == 0,
            "sigaction() failed",
            std::cout << "OSD::SetSignal(): sigaction() failed for " << aSignalType << std::endl
        );
    }
}
#endif

// ----------------------------------------------------------------------------

#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
static OSD_SignalMode currentSignalMode = OSD_SignalMode_Unset;  // NOLINT
#endif

OcctFaultGuard::OcctFaultGuard()
{
#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
    if (currentSignalMode == OSD_SignalMode_Unset) {
        currentSignalMode = OSD_SignalMode_Set;
        setSignal(currentSignalMode);
        enabled = true;
    }
#endif
}

OcctFaultGuard::~OcctFaultGuard()
{
#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
    if (enabled && currentSignalMode == OSD_SignalMode_Set) {
        currentSignalMode = OSD_SignalMode_Unset;
        setSignal(currentSignalMode);
    }
#endif
}

void OcctFaultGuard::run(const std::function<void()>& operation)
{
#if defined(__GNUC__) && (defined(FC_OS_LINUX) || defined(FC_OS_MACOSX))
    OcctFaultGuard guard;
    // Must live in this frame: the signal handler longjmps back to the setjmp below
    Standard_ErrorHandler handler;
    if (setjmp(handler.Label()) != 0) {
        handler.Raise();
    }
#endif
    operation();
}
// NOLINTEND(concurrency-mt-unsafe, cppcoreguidelines-pro-type-member-init)
