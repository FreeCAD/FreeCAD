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

#include "PathUtils.h"

#include <algorithm>
#include <cstdlib>
#include <system_error>

#include <Base/FileInfo.h>
#include <FCConfig.h>

#if defined(FC_OS_WIN32)
# include <windows.h>
#elif defined(FC_OS_MACOSX)
# include <CoreFoundation/CoreFoundation.h>
#endif

namespace fs = std::filesystem;

namespace Base
{

namespace
{

/// The leading "\\server" if std::filesystem doesn't know it as a root name (MinGW), else empty
fs::path::string_type hostPrefix([[maybe_unused]] const fs::path& path)
{
#if defined(FC_OS_WIN32)
    const std::wstring_view native = path.native();
    const auto isSeparator = [&native](std::size_t pos) {
        return native[pos] == L'/' || native[pos] == L'\\';
    };
    if (!path.has_root_name() && native.size() > 2 && isSeparator(0) && isSeparator(1)
        && !isSeparator(2)) {
        const std::size_t end = std::min(native.find_first_of(L"/\\", 2), native.size());
        return L"\\\\" + std::wstring(native.substr(2, end - 2));
    }
#endif
    return {};
}

fs::path makeAbsolute(const fs::path& path, std::error_code& error)
{
    return hostPrefix(path).empty() ? fs::absolute(path, error) : path;
}

#if defined(FC_OS_WIN32)
fs::path rootName(const fs::path& path)
{
    const auto host = hostPrefix(path);
    return host.empty() ? path.root_name() : fs::path(host);
}

/// Expects an existing absolute path
fs::path resolveSymlinks(const fs::path& path)
{
    std::error_code error;
    const fs::path relative = path.relative_path();
    fs::path current = path.root_path();
    for (auto it = relative.begin(); it != relative.end(); ++it) {
        current /= *it;
        if (!fs::is_symlink(current, error)) {
            continue;
        }
        fs::path target = fs::read_symlink(current, error);
        if (error) {
            return path;
        }
        target = current.parent_path() / target;
        for (++it; it != relative.end(); ++it) {
            target /= *it;
        }
        return resolveSymlinks(absolutePath(target));
    }
    return path;
}

bool equalComponent(const fs::path& a, const fs::path& b)
{
    const std::wstring& wa = a.native();
    const std::wstring& wb = b.native();
    return CompareStringOrdinal(
               wa.c_str(),
               static_cast<int>(wa.size()),
               wb.c_str(),
               static_cast<int>(wb.size()),
               TRUE
           )
        == CSTR_EQUAL;
}
#elif defined(FC_OS_MACOSX)
fs::path composed(const fs::path& path)
{
    CFMutableStringRef string = CFStringCreateMutable(kCFAllocatorDefault, 0);
    CFStringAppendCString(string, path.c_str(), kCFStringEncodingUTF8);
    CFStringNormalize(string, kCFStringNormalizationFormC);
    std::string buffer(CFStringGetMaximumSizeOfFileSystemRepresentation(string), '\0');
    const bool converted = CFStringGetCString(
        string,
        buffer.data(),
        static_cast<CFIndex>(buffer.size()),
        kCFStringEncodingUTF8
    );
    CFRelease(string);
    // An empty result means that the path is not valid UTF-8
    return converted && buffer.front() != '\0' ? fs::path(buffer.c_str()) : path;
}
#endif

}  // namespace

fs::path pathFromUtf8(std::string_view utf8)
{
    if (utf8.empty()) {
        return {};
    }

#if defined(FC_OS_WIN32)
    // Prefer Win32 conversion to avoid deprecated codecvt usage on newer toolchains.
    const int required
        = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    if (required > 0) {
        std::wstring wide(static_cast<std::size_t>(required), L'\0');
        const int written = MultiByteToWideChar(
            CP_UTF8,
            0,
            utf8.data(),
            static_cast<int>(utf8.size()),
            wide.data(),
            required
        );
        if (written > 0) {
            return fs::path(std::move(wide));
        }
    }

    // Fallback to existing conversion logic.
    return FileInfo::stringToPath(std::string(utf8));
#else
    return fs::path(std::string(utf8));
#endif
}

std::string pathToGenericUtf8(const fs::path& path)
{
    std::string out = FileInfo::pathToString(path);
#if defined(FC_OS_WIN32)
    std::replace(out.begin(), out.end(), '\\', '/');
#endif
    return out;
}

std::optional<fs::path> pathFromEnv(const char* name)
{
    if (!name || !*name) {
        return std::nullopt;
    }

#if defined(FC_OS_WIN32)
    const std::wstring wideName = pathFromUtf8(name).wstring();
    const DWORD required = GetEnvironmentVariableW(wideName.c_str(), nullptr, 0);
    if (required <= 1) {
        return std::nullopt;
    }
    std::wstring value(required, L'\0');
    const DWORD written = GetEnvironmentVariableW(wideName.c_str(), value.data(), required);
    if (written == 0 || written >= required) {
        return std::nullopt;
    }
    value.resize(written);
    return fs::path(std::move(value));
#else
    const char* value = std::getenv(name);
    if (!value || !*value) {
        return std::nullopt;
    }
    return fs::path(value);
#endif
}

bool isAbsolute(const fs::path& path)
{
    return path.is_absolute() || !hostPrefix(path).empty();
}

fs::path lexicallyNormal(const fs::path& path)
{
    fs::path::string_type host = hostPrefix(path);
    if (host.empty()) {
        return path.lexically_normal();
    }
    return host + fs::path(path.native().substr(host.size())).lexically_normal().native();
}

fs::path absolutePath(const fs::path& path)
{
    std::error_code error;
    const fs::path absolute = makeAbsolute(path, error);
    fs::path::string_type native = lexicallyNormal(error ? path : absolute).native();
#if defined(FC_OS_WIN32)
    if (native.size() >= 2 && native[1] == L':' && native[0] >= L'a' && native[0] <= L'z') {
        native[0] = static_cast<wchar_t>(native[0] - L'a' + L'A');
    }
#endif
    return {native};
}

bool isHidden(const fs::path& path)
{
#if defined(FC_OS_WIN32)
    const DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_HIDDEN) != 0;
#else
    const fs::path name = path.has_filename() ? path.filename() : path.parent_path().filename();
    return name.native().starts_with('.');
#endif
}

fs::path canonicalIfExists(const fs::path& path)
{
    std::error_code error;
    if (!fs::exists(path, error) || error) {
        return path;
    }

#if defined(FC_OS_WIN32)
    return resolveSymlinks(absolutePath(path));
#else
    const fs::path canon = fs::canonical(path, error);
    if (error) {
        return path;
    }
# if defined(FC_OS_MACOSX)
    return composed(canon);
# else
    return canon;
# endif
#endif
}

fs::path lexicallyRelative(const fs::path& path, const fs::path& base)
{
#if defined(FC_OS_WIN32)
    // Same algorithm as path::lexically_relative(), but comparing components
    // case-insensitively, as QDir::relativeFilePath() does on Windows.
    if (!equalComponent(rootName(path), rootName(base)) || isAbsolute(path) != isAbsolute(base)
        || (!path.has_root_directory() && base.has_root_directory())) {
        return {};
    }

    auto a = path.begin();
    auto b = base.begin();
    while (a != path.end() && b != base.end() && equalComponent(*a, *b)) {
        ++a;
        ++b;
    }
    if (a == path.end() && b == base.end()) {
        return fs::path(L".");
    }

    int parents = 0;
    for (; b != base.end(); ++b) {
        if (*b == L"..") {
            --parents;
        }
        else if (!b->empty() && *b != L".") {
            ++parents;
        }
    }
    if (parents < 0) {
        return {};
    }
    if (parents == 0 && (a == path.end() || a->empty())) {
        return fs::path(L".");
    }

    fs::path out;
    for (; parents > 0; --parents) {
        out /= L"..";
    }
    for (; a != path.end(); ++a) {
        out /= *a;
    }
    return out;
#else
    return path.lexically_relative(base);
#endif
}

std::optional<fs::path> normalizePath(const fs::path& path, const NormalizePathOptions& options)
{
    std::error_code error;
    fs::path out = path;

    if (options.makeAbsolute) {
        out = makeAbsolute(out, error);
        if (error) {
            return std::nullopt;
        }
    }

    if (options.weaklyCanonical && hostPrefix(out).empty()) {
        out = fs::weakly_canonical(out, error);
        if (error) {
            return std::nullopt;
        }
    }
    else {
        out = lexicallyNormal(out);
    }

    if (options.createParentDirectories) {
        fs::create_directories(out.parent_path(), error);
        if (error) {
            return std::nullopt;
        }
    }

    return out;
}

}  // namespace Base
