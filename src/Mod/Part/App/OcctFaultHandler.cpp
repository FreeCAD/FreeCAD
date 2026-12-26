// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 FreeCAD contributors
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/
#include "OcctFaultHandler.h"

#include <FCConfig.h>

#include <csetjmp>

#include <Standard_ErrorHandler.hxx>
#include <Standard_Failure.hxx>
#include <Standard_Version.hxx>

#include <Base/Console.h>

#if defined(FC_OS_LINUX) || defined(FC_OS_MACOSX)
# include <csignal>

# include <OSD_SIGBUS.hxx>
# include <OSD_SIGSEGV.hxx>

// Without it Abort throws from the handler instead of jumping to the OCC_CATCH_SIGNALS frame
# ifndef OCC_CONVERT_SIGNALS
#  error "Part must be compiled with OCC_CONVERT_SIGNALS"
# endif

// OCCT 8 removed NewInstance/Jump in favor of Standard_ErrorHandler::Abort
# if OCC_VERSION_HEX >= 0x080000
#  define OSD_SIGNAL_JUMP(Type, msg) Standard_ErrorHandler::Abort(Type(msg))
# else
#  define OSD_SIGNAL_JUMP(Type, msg) Type::NewInstance(msg)->Jump()
# endif

namespace
{
struct sigaction previousSegvAction {};  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
struct sigaction previousBusAction {};  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

void processFaultHandler(const int signal, siginfo_t* info, void* context)
{
    if (Standard_ErrorHandler::IsInTryBlock()) {
        // longjmp leaves the handler without unblocking the signal; a later fault would kill us
        sigset_t set;
        sigemptyset(&set);
        sigaddset(&set, signal);
        sigprocmask(SIG_UNBLOCK, &set, nullptr);
        // Throwing from a signal handler cannot be caught on macOS arm64, so jump instead
        if (signal == SIGBUS) {
            OSD_SIGNAL_JUMP(OSD_SIGBUS, "SIGBUS 'bus error' detected.");
        }
        else {
            OSD_SIGNAL_JUMP(OSD_SIGSEGV, "SIGSEGV 'segmentation violation' detected.");
        }
        return;
    }
    // Call the previous handler directly: raise() would hand the crash reporter a new siginfo
    // without the fault address, and macOS siginfo cannot tell a sent signal from a real fault
    const struct sigaction& previous = signal == SIGBUS ? previousBusAction : previousSegvAction;
    sigaction(signal, &previous, nullptr);
    if ((previous.sa_flags & SA_SIGINFO) != 0) {
        previous.sa_sigaction(signal, info, context);
    }
    else if (previous.sa_handler != SIG_DFL && previous.sa_handler != SIG_IGN) {
        previous.sa_handler(signal);
    }
    else {
        raise(signal);
    }
}
}  // namespace
#endif

void Part::installOcctFaultHandlers()
{
#if defined(FC_OS_LINUX) || defined(FC_OS_MACOSX)
    static bool installed = false;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    if (installed) {
        return;
    }
    installed = true;
    struct sigaction action {};
    sigemptyset(&action.sa_mask);
    // SA_ONSTACK keeps the crash reporter's alternate stack for faults outside a guard
    action.sa_flags = SA_SIGINFO | SA_ONSTACK;
    action.sa_sigaction = processFaultHandler;
    sigaction(SIGSEGV, &action, &previousSegvAction);
    sigaction(SIGBUS, &action, &previousBusAction);
#endif
}

void Part::catchOcctFaults(const std::function<void()>& operation)
{
#ifdef OCC_CONVERT_SIGNALS
    // OCC_CATCH_SIGNALS expanded by hand. The handler is the only local, so the jump clobbers none
    Standard_ErrorHandler handler;
    if (setjmp(handler.Label()) != 0) {
        // Only a fault jumps here, so outer guards that see the rethrown failure stay quiet
        Base::Console().warning(
            "Recovered from a crash in OpenCASCADE. The application state may be damaged. "
            "Save the document under a new name and restart.\n"
        );
# if OCC_VERSION_HEX >= 0x080000
        handler.Raise();
# else
        handler.Catches(STANDARD_TYPE(Standard_Failure));
        handler.Error()->Reraise();
# endif
    }
#endif
    operation();
}
