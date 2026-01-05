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

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#ifndef FC_GLOBAL_H
# include <FCGlobal.h>
#endif

namespace Base
{

struct BaseExport NormalizePathOptions
{
    bool makeAbsolute {true};
    bool weaklyCanonical {true};
    bool createParentDirectories {false};
};

/// Convert a UTF-8 encoded string to a platform filesystem path.
/// On Windows this produces a wide path.
BaseExport std::filesystem::path pathFromUtf8(std::string_view utf8);

/// Convert a path to a UTF-8 string with '/' as directory separator.
/// On Windows backslashes are replaced; on other platforms the path is unchanged.
BaseExport std::string pathToGenericUtf8(const std::filesystem::path& path);

/// Read an environment variable as a path.
/// On Windows the wide environment is read, so values outside the ANSI code page are preserved.
/// Returns std::nullopt if the variable is unset or empty.
BaseExport std::optional<std::filesystem::path> pathFromEnv(const char* name);

/// Like path.is_absolute(), but also true for "//server/share" in MinGW builds, where
/// std::filesystem doesn't know "//server" as a root name.
BaseExport bool isAbsolute(const std::filesystem::path& path);

/// Like path.lexically_normal(), but keeps the "//server" in MinGW builds.
BaseExport std::filesystem::path lexicallyNormal(const std::filesystem::path& path);

/// Lexically normalized absolute path. On Windows the drive letter is upper-cased, as Qt does,
/// so that paths differing only in the drive letter case compare equal.
BaseExport std::filesystem::path absolutePath(const std::filesystem::path& path);

/// Returns the absolute path with symlinks resolved if it exists, otherwise returns the input
/// unchanged. Like Qt's canonicalFilePath(), and unlike std::filesystem::canonical(), the result
/// stays comparable with paths that were not canonicalized:
/// - On Windows only symlinks are resolved. Mapped and subst drives, junctions, short names and
///   the letter case are kept. Symlinks are not resolved in MinGW builds.
/// - On macOS the result is composed (NFC), while names may be stored decomposed.
BaseExport std::filesystem::path canonicalIfExists(const std::filesystem::path& path);

/// Tells whether the file or directory is hidden, on Windows by its attribute,
/// so false if it doesn't exist; elsewhere by the leading dot of its name.
BaseExport bool isHidden(const std::filesystem::path& path);

/// Lexical relative path from base to path, like path.lexically_relative(base).
/// On Windows components are compared case-insensitively.
/// Returns an empty path if there is no relative path, e.g. on another drive.
BaseExport std::filesystem::path lexicallyRelative(
    const std::filesystem::path& path,
    const std::filesystem::path& base
);

/// Best-effort normalize a path (absolute + weakly_canonical) and optionally create parents.
/// Returns std::nullopt if normalization fails.
BaseExport std::optional<std::filesystem::path> normalizePath(
    const std::filesystem::path& path,
    const NormalizePathOptions& options = {}
);

}  // namespace Base
