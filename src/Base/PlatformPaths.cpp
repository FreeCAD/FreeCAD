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

#include "PlatformPaths.h"

#include <cstdlib>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <Base/FileInfo.h>
#include <Base/PathUtils.h>
#include <FCConfig.h>

#if defined(FC_OS_LINUX) || defined(FC_OS_CYGWIN) || defined(FC_OS_BSD) || defined(FC_OS_MACOSX)
# include <pwd.h>
# include <unistd.h>
#endif

#if defined(FC_OS_WIN32)
# include <windows.h>
# include <knownfolders.h>
# include <shlobj.h>
#endif

namespace fs = std::filesystem;

namespace Base
{

namespace
{

fs::path pathFromEnvOrDefault(const char* envKey, fs::path fallback)
{
    if (auto value = pathFromEnv(envKey); value) {
        return *value;
    }
    return fallback;
}

bool isExecutableFile(const fs::path& path)
{
    std::error_code error;
    if (!fs::is_regular_file(path, error) || error) {
        return false;
    }

#if !defined(FC_OS_WIN32)
    return access(path.c_str(), X_OK) == 0;
#else
    return true;
#endif
}

#if defined(FC_OS_WIN32)
fs::path knownFolder(REFKNOWNFOLDERID id)
{
    PWSTR widePath = nullptr;
    const HRESULT hr = SHGetKnownFolderPath(id, KF_FLAG_DEFAULT, nullptr, &widePath);
    fs::path out;
    if (SUCCEEDED(hr) && widePath) {
        out = fs::path(widePath);
    }
    // Must be freed even when the call fails.
    CoTaskMemFree(widePath);
    return out;
}

fs::path userProfileFallback()
{
    if (auto value = pathFromEnv("USERPROFILE"); value) {
        return *value;
    }

    auto drive = pathFromEnv("HOMEDRIVE");
    auto homepath = pathFromEnv("HOMEPATH");
    if (drive && homepath) {
        return *drive / *homepath;
    }
    return fs::path("C:\\");
}
#elif defined(FC_OS_MACOSX)
// Home directory of the effective user, independent of $HOME, like
// NSSearchPathForDirectoriesInDomains which Qt uses for ~/Library locations.
fs::path effectiveUserHome()
{
    struct passwd pwd {};
    struct passwd* result {};
    std::vector<char> buffer(16384);
    if (getpwuid_r(geteuid(), &pwd, buffer.data(), buffer.size(), &result) == 0 && result
        && result->pw_dir) {
        return fs::path(result->pw_dir);
    }
    return {};
}

// Per-user temporary directory as returned by NSTemporaryDirectory().
fs::path darwinUserTempDir()
{
    const std::size_t size = confstr(_CS_DARWIN_USER_TEMP_DIR, nullptr, 0);
    if (size == 0) {
        return {};
    }
    std::vector<char> buffer(size);
    if (confstr(_CS_DARWIN_USER_TEMP_DIR, buffer.data(), buffer.size()) == 0) {
        return {};
    }
    return fs::path(buffer.data());
}
#else
// XDG base directory variables must hold absolute paths; relative values are ignored.
fs::path xdgPathOrDefault(const char* envKey, fs::path fallback)
{
    if (auto value = pathFromEnv(envKey); value && value->is_absolute()) {
        return *value;
    }
    return fallback;
}
#endif

}  // namespace

char pathListSeparator() noexcept
{
#if defined(FC_OS_WIN32)
    return ';';
#else
    return ':';
#endif
}

std::optional<std::string> environmentVariableUtf8(const char* key)
{
    if (const auto value = pathFromEnv(key)) {
        return FileInfo::pathToString(*value);
    }
    return std::nullopt;
}

StandardPaths standardPaths()
{
    StandardPaths paths;

#if defined(FC_OS_WIN32)
    paths.home = knownFolder(FOLDERID_Profile);
    if (paths.home.empty()) {
        paths.home = userProfileFallback();
    }

    paths.config = knownFolder(FOLDERID_RoamingAppData);
    if (paths.config.empty()) {
        paths.config = pathFromEnvOrDefault("APPDATA", paths.home / "AppData" / "Roaming");
    }
    paths.data = paths.config;

    fs::path localAppData = knownFolder(FOLDERID_LocalAppData);
    if (localAppData.empty()) {
        localAppData = pathFromEnvOrDefault("LOCALAPPDATA", paths.home / "AppData" / "Local");
    }
    // Same location as Qt's QStandardPaths::GenericCacheLocation
    paths.cache = localAppData / "cache";

    std::wstring tempBuf(MAX_PATH + 1, L'\0');
    DWORD len = GetTempPathW(static_cast<DWORD>(tempBuf.size()), tempBuf.data());
    if (len > 0 && len < tempBuf.size()) {
        tempBuf.resize(len);
        paths.temp = fs::path(tempBuf);

        std::wstring longBuf(32768, L'\0');
        len = GetLongPathNameW(tempBuf.c_str(), longBuf.data(), static_cast<DWORD>(longBuf.size()));
        if (len > 0 && len < longBuf.size()) {
            longBuf.resize(len);
            paths.temp = fs::path(longBuf);
        }
    }
    if (paths.temp.empty()) {
        paths.temp = localAppData;
    }
#elif defined(FC_OS_MACOSX)
    fs::path home = pathFromEnv("HOME").value_or(fs::path());
    const fs::path userHome = effectiveUserHome();
    if (home.empty()) {
        home = userHome;
    }
    const fs::path library = (userHome.empty() ? home : userHome) / "Library";

    paths.home = home;
    paths.config = library / "Preferences";
    paths.data = library / "Application Support";
    paths.cache = library / "Caches";
    paths.temp = pathFromEnvOrDefault("TMPDIR", darwinUserTempDir());
    if (paths.temp.empty()) {
        paths.temp = fs::path("/tmp");
    }
#else
    fs::path home = pathFromEnv("HOME").value_or(fs::path());
    if (home.empty()) {
        struct passwd pwd {};
        struct passwd* result {};
        std::vector<char> buffer(16384);
        if (getpwuid_r(getuid(), &pwd, buffer.data(), buffer.size(), &result) == 0 && result) {
            home = fs::path(pwd.pw_dir);
        }
    }

    paths.home = home;
    paths.config = xdgPathOrDefault("XDG_CONFIG_HOME", home / ".config");
    paths.data = xdgPathOrDefault("XDG_DATA_HOME", home / ".local" / "share");
    paths.cache = xdgPathOrDefault("XDG_CACHE_HOME", home / ".cache");
    paths.temp = pathFromEnvOrDefault("TMPDIR", fs::path("/tmp"));
#endif

    // Like QStandardPaths, only the temporary directory is resolved; the user
    // directories keep the form the user sees (symlinks, junctions, mapped drives).
    paths.temp = canonicalIfExists(paths.temp);

    return paths;
}

std::filesystem::path resolveExecutablePath(const char* argv0)
{
    if (!argv0 || !*argv0) {
        return {};
    }

    const std::string argv0String(argv0);
    const bool hasSeparator = (argv0String.find('/') != std::string::npos)
        || (argv0String.find('\\') != std::string::npos);

    if (hasSeparator) {
        std::error_code error;
        fs::path p = pathFromUtf8(argv0String);
        fs::path abs = fs::absolute(p, error);
        if (error || !isExecutableFile(abs)) {
            return {};
        }
        return canonicalIfExists(abs);
    }

    auto pathEnv = environmentVariableUtf8("PATH");
#if !defined(FC_OS_WIN32)
    if (!pathEnv) {
        // Default search path, as QStandardPaths::findExecutable() uses.
        const std::size_t size = confstr(_CS_PATH, nullptr, 0);
        if (size > 0) {
            std::vector<char> buffer(size);
            if (confstr(_CS_PATH, buffer.data(), buffer.size()) > 0) {
                pathEnv = std::string(buffer.data());
            }
        }
    }
#endif
    if (!pathEnv) {
        return {};
    }

    const char separator = pathListSeparator();
    std::string_view view(*pathEnv);
    while (true) {
        const std::size_t pos = view.find(separator);
        const std::string_view part = view.substr(0, pos);
        fs::path dir = part.empty() ? fs::path(".") : pathFromUtf8(part);
        std::vector<fs::path> candidates;
        candidates.emplace_back(dir / pathFromUtf8(argv0String));
#if defined(FC_OS_WIN32)
        candidates.emplace_back(dir / pathFromUtf8(argv0String + ".exe"));
        candidates.emplace_back(dir / pathFromUtf8(argv0String + ".com"));
#endif
        for (const auto& cand : candidates) {
            if (isExecutableFile(cand)) {
                return canonicalIfExists(cand);
            }
        }
        if (pos == std::string_view::npos) {
            break;
        }
        view.remove_prefix(pos + 1);
    }

    return {};
}

}  // namespace Base
