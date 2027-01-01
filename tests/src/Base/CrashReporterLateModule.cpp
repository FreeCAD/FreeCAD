// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
// SPDX-FileNotice: Part of the FreeCAD project.

#ifdef _MSC_VER  // Only built with MSVC, but linters look at this file on every platform
# include <atomic>

/// Call a function, so that this module is on the stack while it runs.
extern "C" __declspec(dllexport) void callBack(void (*function)())
{
    function();
    std::atomic_signal_fence(std::memory_order_seq_cst);  // defeat tail-call
}
#endif
