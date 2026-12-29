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

#include "Format.h"

#include <FCGlobal.h>

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

namespace Base::CrashReporter
{

/**
 * The parts of an executable or shared library file that identify it to a symbol server, and that
 * are needed to work out where it was loaded.
 */
struct ModuleFileInfo
{
    /// The address the linker laid the module out for, before any relocation by the loader
    std::uint64_t preferredBase = 0;

    /// The size of the module once it is mapped into memory (*not* the size of the file)
    std::uint64_t size = 0;

    /// See ParsedModule::debugID
    std::optional<std::string> debugID {};

    /// See ParsedModule::codeID
    std::optional<std::string> codeID {};
};

/**
 * Read the identity of a 64-bit PE, ELF, or Mach-O file.
 *
 * Every format is supported on every platform. The file is treated as untrusted: anything that is
 * truncated, corrupt, or not a recognized format gives a `nullopt` rather than an exception.
 *
 * @param path The UTF-8-encoded path to the file
 * @param architecture Which slice to read from a Mach-O universal binary: ignored for other files
 */
[[nodiscard]] std::optional<ModuleFileInfo> BaseExport
readModuleFile(const std::string& path, Architecture architecture);

/**
 * Determine if a file might have been replaced after a given time.
 *
 * Package managers usually preserve the original modification time of the files they install, so
 * this also checks the time that the file's metadata was last changed (POSIX), or that the file was
 * created (Windows). A file whose timestamps can't be read is reported as changed.
 *
 * @param path The UTF-8-encoded path to the file
 * @param when The time to compare to
 */
[[nodiscard]] bool BaseExport
moduleFileChangedSince(const std::string& path, std::chrono::system_clock::time_point when);

/**
 * Find a module that was recorded by an AppImage.
 *
 * An AppImage is mounted at a different temporary path every time it is launched, so the paths in a
 * crash report don't exist by the time the report is read. If the path is inside an AppImage mount,
 * replace that mount point with the current one.
 *
 * @param path The path as recorded in the crash report
 * @param currentMountPoint Where the running AppImage is mounted: if empty, nothing is changed
 */
[[nodiscard]] std::string BaseExport
relocateAppImagePath(const std::string& path, const std::string& currentMountPoint);

}  // namespace Base::CrashReporter
