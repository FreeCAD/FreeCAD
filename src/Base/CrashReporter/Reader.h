// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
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

#pragma once
#include <FCGlobal.h>
#include "Format.h"

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>
#include <optional>

#include <Base/Exception.h>

namespace Base::CrashReporter
{

struct ParsedFrame
{
    // Raw Data
    std::uint64_t rawAddress = 0;
    std::optional<std::uint64_t> moduleOffset {};
    // NOTE: Nothing that leaves the Reader may contain PII. Both modulePath and file arrive as
    // absolute paths from the machine that did the build, which for a self-built FreeCAD means
    // the developer's home directory, so both are reduced before they are stored here.
    std::string modulePath {};  // Filename only

    // Symbolicated frame
    std::optional<std::string> symbol {};
    std::optional<std::string> file {};  // Relative to the source root where that can be determined
    std::optional<std::uint32_t> line {};
    bool isInline {false};
};

/**
 * An executable or shared library from the stack.
 *
 * This is everything that's needed to look up a frame's `rawAddress` in debug symbols that are
 * stored somewhere else (e.g. on a symbol server).
 */
struct ParsedModule
{
    std::string name {};  // Filename only, the same as ParsedFrame::modulePath: no PII

    /// The address of the start of the module in the process that crashed
    std::uint64_t loadAddress = 0;

    /// The size of the module in memory
    std::uint64_t size = 0;

    /// Uniquely identifies this build of the module and its debug symbols, if the linker stored an
    /// ID in it. All are lowercase hexadecimal:
    ///   Windows: the PDB GUID and age, "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx-a"
    ///   Linux: the GNU build ID (usually 40 digits)
    ///   macOS: the Mach-O UUID, "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx"
    std::optional<std::string> debugID {};

    /// Windows only: the timestamp and size used to look up the module itself on a symbol server
    std::optional<std::string> codeID {};
};

struct ParsedCrashReport
{
    std::string pathToRawReportFile {};

    std::optional<std::uint64_t> faultAddress {};
    std::uint64_t threadID = 0;
    std::chrono::system_clock::time_point timestamp {};

    std::uint32_t processID = 0;
    std::uint32_t code = 0;  // Signal number or SEH ExceptionCode
    std::string faultName {};

    bool partialWrite {false};
    bool captureWasSignalSafe {false};

    std::optional<std::string> buildID {};
    std::optional<std::string> minidumpPath {};

    OS osID = OS::None;

    // Note that osVersion is always going to be the *reading* version, not the *crashing* version:
    // the code to get the version can't be run async-signal-safe during a crash, so some tiny
    // percentage of the time (an OS upgrade between the crash and the reload) this will be wrong.
    std::optional<std::string> osVersion {};

    Architecture architectureID = Architecture::None;

    std::uint8_t freecadVersionMajor = 0;
    std::uint8_t freecadVersionMinor = 0;
    std::uint8_t freecadVersionPatch = 0;
    std::string freecadVersionSuffix {};

    bool symbolicated = false;
    std::vector<ParsedFrame> stackFrames {};

    /// The modules in the stack that could be identified. This information isn't in the crash
    /// report file: to keep the crash handler simple it is read from the modules' own files when
    /// the report is parsed. A module is left out if that can't be done reliably, for example
    /// because FreeCAD or the module was updated after the crash.
    std::vector<ParsedModule> modules {};
};

/**
 * Parse and symbolicate a FreeCAD Crash Report file
 *
 * This should be run with the exact version of FreeCAD that created the file in the first place.
 * If it's run on a different version (maybe because of a software upgrade), the stack is *not*
 * symbolicated, even if cpptrace is available.
 *
 * It is expected to be run on the next successful startup of FreeCAD after the crash occurred.
 * Throws a `Base::BadFormatError` if the file format is broken, or some other derivative of
 * `Base::Exception` for various file-reading errors, etc. A *truncated* file is treated as a
 * non-fatal failure. The parser will do its best to read the file, and will set the `partialWrite`
 * flag.
 *
 * \returns a ParsedCrashReport with symbol information (depending on the availability of debug
 * symbols that symbolication may be more or less complete).
 */
[[nodiscard]] ParsedCrashReport BaseExport parse(const std::string& pathToRawReportFile);

/**
 * Clean up a set of stack frames from a crash report by eliminating the top few frames that
 * represent the crash handling code itself.
 *
 * @param frames The original list of stack frames from a parsed crash report
 * @return An updated list, stripped of the report-generation plumbing
 */
[[nodiscard]] std::vector<ParsedFrame> BaseExport trimLeadingPlumbingFrames(
    const std::vector<ParsedFrame>& frames
);

}  // namespace Base::CrashReporter
