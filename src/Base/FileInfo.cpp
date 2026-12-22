// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2005 Jürgen Riegel <juergen.riegel@web.de>              *
 *                                                                         *
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU Library General Public License (LGPL)   *
 *   as published by the Free Software Foundation; either version 2 of     *
 *   the License, or (at your option) any later version.                   *
 *   for detail see the LICENCE text file.                                 *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful,            *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with FreeCAD; if not, write to the Free Software        *
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
 *   USA                                                                   *
 *                                                                         *
 ***************************************************************************/

#include <FCConfig.h>

#include <algorithm>
#include <cctype>
#include <codecvt>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string_view>
#include <system_error>
#ifdef FC_OS_WIN32
# include <Windows.h>
#else
# include <unistd.h>
#endif

#include "FileInfo.h"
#include "Exception.h"
#include "TimeInfo.h"
#include "Tools.h"

using namespace Base;
namespace fs = std::filesystem;

//**********************************************************************************
// helper

#ifdef FC_OS_WIN32
std::string ConvertFromWideString(const std::wstring& string)
{
    return Tools::wstringToString(string);
}

std::wstring ConvertToWideString(const std::string& string)
{
    int neededSize = MultiByteToWideChar(CP_UTF8, 0, string.c_str(), -1, 0, 0);
    wchar_t* wideCharString = new wchar_t[static_cast<size_t>(neededSize)];
    MultiByteToWideChar(CP_UTF8, 0, string.c_str(), -1, wideCharString, neededSize);
    std::wstring wideString(wideCharString);
    delete[] wideCharString;
    wideCharString = NULL;
    return wideString;
}
#endif


//**********************************************************************************
// FileInfo


FileInfo::FileInfo(std::string fileName)
{
    setFile(std::move(fileName));
}

const std::string& FileInfo::getTempPath()
{
    static std::string tempPath;

    if (tempPath.empty()) {
        tempPath = directoryToString(fs::temp_directory_path());
    }

    return tempPath;
}

std::string FileInfo::getTempFileName(const char* FileName, const char* Path)
{
    // FIXME: To avoid race conditions we should rather return a file pointer
    // than a file name.
#ifdef FC_OS_WIN32
    wchar_t buf[MAX_PATH + 2];

    // Path where the file is located
    std::wstring path;
    if (Path) {
        path = ConvertToWideString(std::string(Path));
    }
    else {
        path = ConvertToWideString(getTempPath());
    }

    // File name in the path
    std::wstring file;
    if (FileName) {
        file = ConvertToWideString(std::string(FileName));
    }
    else {
        file = L"FCTempFile";
    }


    // this already creates the file
    GetTempFileNameW(path.c_str(), file.c_str(), 0, buf);
    DeleteFileW(buf);

    return std::string(ConvertFromWideString(std::wstring(buf)));
#else
    std::string buf;

    // Path where the file is located
    if (Path) {
        buf = Path;
    }
    else {
        buf = getTempPath();
    }

    // File name in the path
    if (FileName) {
        buf += "/";
        buf += FileName;
        buf += "XXXXXX";
    }
    else {
        buf += "/fileXXXXXX";
    }

    std::vector<char> vec;
    std::copy(buf.begin(), buf.end(), std::back_inserter(vec));
    vec.push_back('\0');

    /* coverity[secure_temp] mkstemp uses 0600 as the mode and is safe */
    int id = mkstemp(vec.data());
    if (id > -1) {
        FILE* file = fdopen(id, "w");
        fclose(file);
        vec.pop_back();  // remove '\0'
        std::string str(vec.begin(), vec.end());
        buf.swap(str);
        unlink(buf.c_str());
    }
    return buf;
#endif
}

fs::path FileInfo::stringToPath(const std::string& str)
{
#ifdef FC_OS_WIN32
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
    fs::path path(converter.from_bytes(str));
#else
    fs::path path(str);
#endif
    return path;
}

std::string FileInfo::pathToString(const fs::path& path)
{
#ifdef FC_OS_WIN32
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
    return converter.to_bytes(path.wstring());
#else
    return path.string();
#endif
}

std::string FileInfo::directoryToString(const fs::path& path)
{
    // Appending an empty name adds a separator only where the path does not end with one
    return pathToString(path / "");
}

void FileInfo::setFile(std::string name)
{
    if (name.empty()) {
        FileName.clear();
        return;
    }

    FileName = std::move(name);

    // keep the UNC paths intact
    if (FileName.substr(0, 2) == std::string("\\\\")) {
        std::replace(FileName.begin() + 2, FileName.end(), '\\', '/');
    }
    else {
        std::replace(FileName.begin(), FileName.end(), '\\', '/');
    }
}

std::string FileInfo::filePath() const
{
    return FileName;
}

namespace
{
constexpr std::string_view uncPrefix {"//"};

std::string withForwardSlashes(std::string path)
{
    std::ranges::replace(path, '\\', '/');
    return path;
}

bool startsWithCaseInsensitive(std::string_view text, std::string_view prefix)
{
    return text.size() >= prefix.size()
        && std::ranges::equal(text.substr(0, prefix.size()), prefix, [](char lhs, char rhs) {
               return std::tolower(static_cast<unsigned char>(lhs))
                   == std::tolower(static_cast<unsigned char>(rhs));
           });
}

/// Strips a "?/" or "./" device-namespace prefix, returning whether one was present.
bool removeDeviceNamespacePrefix(std::string_view& path)
{
    if (path.starts_with("?/") || path.starts_with("./")) {
        path.remove_prefix(2);
        return true;
    }
    return false;
}

bool isDriveRoot(std::string_view path)
{
    return path.size() >= 2 && std::isalpha(static_cast<unsigned char>(path[0])) != 0
        && path[1] == ':' && (path.size() == 2 || path[2] == '/');
}
}  // namespace

bool FileInfo::isNetworkPath() const
{
    const std::string path = withForwardSlashes(FileName);
    if (!path.starts_with(uncPrefix)) {
        return false;
    }
    std::string_view rest = std::string_view(path).substr(uncPrefix.size());
    return !(removeDeviceNamespacePrefix(rest) && isDriveRoot(rest));
}

std::string FileInfo::networkHost() const
{
    const std::string path = withForwardSlashes(FileName);
    if (!path.starts_with(uncPrefix)) {
        return {};
    }
    std::string_view rest = std::string_view(path).substr(uncPrefix.size());
    if (removeDeviceNamespacePrefix(rest)) {
        constexpr std::string_view uncNamespace {"UNC/"};
        if (!startsWithCaseInsensitive(rest, uncNamespace)) {
            return {};
        }
        rest.remove_prefix(uncNamespace.size());
    }
    std::string host {rest.substr(0, rest.find('/'))};
    std::ranges::transform(host, host.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return host;
}

std::string FileInfo::fileName() const
{
    return FileName.substr(FileName.find_last_of('/') + 1);
}

std::string FileInfo::dirPath() const
{
    std::size_t last_pos {};
    std::string retval;
    last_pos = FileName.find_last_of('/');
    if (last_pos != std::string::npos) {
        retval = FileName.substr(0, last_pos);
    }
    else {
        retval = pathToString(fs::current_path());
    }
    return retval;
}

std::string FileInfo::fileNamePure() const
{
    std::string temp = fileName();
    std::string::size_type pos = temp.find_last_of('.');

    if (pos != std::string::npos) {
        return temp.substr(0, pos);
    }

    return temp;
}

std::wstring FileInfo::toStdWString() const
{
    // As FileName is UTF-8 is encoded we have to convert it
    // for Windows because the path names are UTF-16 encoded.
#ifdef FC_OS_WIN32
    return ConvertToWideString(FileName);
#else
    // On other platforms it's discouraged to use wchar_t for file names
    throw Base::FileException("Cannot use FileInfo::toStdWString() on this platform");
#endif
}

std::string FileInfo::extension() const
{
    std::string::size_type pos = FileName.find_last_of('.');
    if (pos == std::string::npos) {
        return {};
    }
    return FileName.substr(pos + 1);
}

std::string FileInfo::completeExtension() const
{
    std::string::size_type pos = FileName.find_first_of('.');
    if (pos == std::string::npos) {
        return {};
    }
    return FileName.substr(pos + 1);
}

bool FileInfo::hasExtension(const char* Ext) const
{
#ifdef FC_OS_WIN32
    return _stricmp(Ext, extension().c_str()) == 0;
#else
    return strcasecmp(Ext, extension().c_str()) == 0;
#endif
}

bool FileInfo::hasExtension(std::initializer_list<const char*> Exts) const
{
    return std::ranges::any_of(Exts, [this](const char* ext) { return hasExtension(ext); });
}

namespace
{
/// Get the status of a path **without throwing**. A missing path is reported as `not_found`. Any
/// other error means the entry exists but cannot be inspected, e.g. an AF_UNIX socket on Windows.
fs::file_status statusNoThrow(const fs::path& path) noexcept
{
    std::error_code ec;
    fs::file_status status = fs::status(path, ec);
    if (status.type() == fs::file_type::none) {
        return fs::file_status(fs::file_type::unknown);
    }
    return status;
}
}  // namespace

bool FileInfo::exists() const
{
    fs::path path(stringToPath(FileName));
    return fs::exists(statusNoThrow(path));
}

bool FileInfo::isReadable() const
{
    fs::path path = stringToPath(FileName);
    fs::file_status stat = statusNoThrow(path);
    if (!fs::exists(stat) || stat.permissions() == fs::perms::unknown) {
        return false;
    }
    fs::perms perms = stat.permissions();
    return (perms & fs::perms::owner_read) == fs::perms::owner_read;
}

bool directoryIsWritable(const fs::path& dir)
{
    try {
        if (!fs::exists(dir) || !fs::is_directory(dir)) {
            return false;
        }
        fs::path test_file = dir / (".fs_perm_test_" + std::to_string(std::rand()) + ".tmp");
        {
            std::ofstream ofs(test_file);
            if (!ofs) {
                return false;
            }
        }
        std::error_code ec;
        fs::remove(test_file, ec);
        return true;
    }
    catch (...) {
        return false;
    }
}

bool FileInfo::isWritable() const
{
    fs::path path = stringToPath(FileName);
    fs::file_status stat = statusNoThrow(path);
    if (!fs::exists(stat) || stat.permissions() == fs::perms::unknown) {
        return false;
    }
    if (fs::is_directory(stat)) {
        return directoryIsWritable(path);
    }
#ifdef FC_OS_WIN32
    // convert filename from UTF-8 to windows WSTRING
    std::wstring fileNameWstring = toStdWString();
    // requires import of <windows.h>
    // Use explicit wide API: FreeCAD does not rely on the UNICODE macro being set.
    DWORD attributes = GetFileAttributesW(fileNameWstring.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        // Log the error?
        std::clog << "GetFileAttributes failed for file: " << FileName << '\n';
        // usually indicates some kind of network file issue, so the file is probably not writable
        return false;
    }
    if ((attributes & FILE_ATTRIBUTE_READONLY) != 0) {
        return false;
    }
    // TEST if file is truly writable, because windows ACL does not map well to POSIX perms,
    //  and there are other potential blockers (app or shared file locks, etc)
    HANDLE hFile = CreateFileW(
        fileNameWstring.c_str(),
        GENERIC_WRITE,
        0,  // ----> no sharing: fail if anyone else has it open
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        if (err == ERROR_SHARING_VIOLATION || err == ERROR_LOCK_VIOLATION) {
            return false;
        }
        return false;
    }
    if (!CloseHandle(hFile)) {
        std::clog << "CloseHandle failed for file: " << FileName
                  << " while checking for write access." << '\n';
    }
#endif
    fs::perms perms = stat.permissions();
    return (perms & fs::perms::owner_write) == fs::perms::owner_write;
}

bool FileInfo::setPermissions(Permissions perms)
{
    fs::perms mode = fs::perms::none;

    if (perms & FileInfo::ReadOnly) {
        mode |= fs::perms::owner_read;
    }
    if (perms & FileInfo::WriteOnly) {
        mode |= fs::perms::owner_write;
    }

    if (mode == fs::perms::none) {  // bad argument
        return false;
    }

    fs::path file_path = stringToPath(FileName);
    if (!fs::exists(statusNoThrow(file_path))) {
        return false;
    }

    std::error_code ec;
    fs::permissions(file_path, mode, ec);
    if (ec) {
        return false;
    }
    return statusNoThrow(file_path).permissions() == mode;
}

bool FileInfo::isFile() const
{
    fs::file_status stat = statusNoThrow(stringToPath(FileName));
    if (fs::exists(stat)) {
        return fs::is_regular_file(stat);
    }

    // TODO: Check for valid file name
    return true;
}

bool FileInfo::isDir() const
{
    fs::file_status stat = statusNoThrow(stringToPath(FileName));
    return fs::is_directory(stat);
}

bool FileInfo::isSymlink() const
{
    fs::path path = stringToPath(FileName);
    if (fs::exists(statusNoThrow(path))) {
        std::error_code ec;
        return fs::is_symlink(fs::symlink_status(path, ec));
    }

    return false;
}

unsigned int FileInfo::size() const
{
    std::error_code ec;
    auto bytes = fs::file_size(stringToPath(FileName), ec);
    if (ec) {
        return 0;
    }

    return static_cast<unsigned int>(bytes);
}

template<typename TP>
std::time_t to_time_t(TP tp)
{
    using namespace std::chrono;
    auto sctp = time_point_cast<system_clock::duration>(tp - TP::clock::now() + system_clock::now());
    return system_clock::to_time_t(sctp);
}

TimeInfo FileInfo::lastModified() const
{
    TimeInfo ti = TimeInfo::null();

    std::error_code ec;
    auto time = fs::last_write_time(stringToPath(FileName), ec);
    if (!ec) {
        ti.setTime_t(to_time_t(time));
    }

    return ti;
}

bool FileInfo::deleteFile() const
{
    try {
        fs::path path = stringToPath(FileName);
        return fs::remove(path);
    }
    catch (const fs::filesystem_error& e) {
        std::clog << e.what() << '\n';
        return false;
    }
}

bool FileInfo::renameFile(const char* NewName)
{
    try {
        fs::path old_path = stringToPath(FileName);
        fs::path new_path = stringToPath(NewName);
        fs::rename(old_path, new_path);
        FileName = NewName;
        return true;
    }
    catch (const fs::filesystem_error& e) {
        std::clog << "Error in renameFile: " << e.what() << '\n';
        return false;
    }
}

bool FileInfo::copyTo(const char* NewName) const
{
    try {
        fs::path old_path = stringToPath(FileName);
        fs::path new_path = stringToPath(NewName);
        fs::copy(old_path, new_path);
        return true;
    }
    catch (const fs::filesystem_error&) {
        return false;
    }
}

bool FileInfo::createDirectory() const
{
    try {
        fs::path path(stringToPath(FileName));
        return fs::create_directory(path);
    }
    catch (const fs::filesystem_error&) {
        return false;
    }
}

bool FileInfo::createDirectories() const
{
    try {
        fs::path path(stringToPath(FileName));
        if (fs::exists(path)) {
            return true;
        }

        return fs::create_directories(path);
    }
    catch (const fs::filesystem_error&) {
        return false;
    }
}

bool FileInfo::deleteDirectory() const
{
    if (!isDir()) {
        return false;
    }

    try {
        fs::path path = stringToPath(FileName);
        return fs::remove(path);
    }
    catch (const fs::filesystem_error& e) {
        std::clog << e.what() << '\n';
        return false;
    }
}

bool FileInfo::deleteDirectoryRecursive() const
{
    if (!isDir()) {
        return false;
    }

    try {
        fs::path path = stringToPath(FileName);
        return fs::remove_all(path) > 0;
    }
    catch (const fs::filesystem_error& e) {
        std::clog << e.what() << '\n';
        return false;
    }
}

std::vector<Base::FileInfo> FileInfo::getDirectoryContent() const
{
    std::error_code ec;
    std::vector<Base::FileInfo> list;
    fs::path path = stringToPath(FileName);

    for (const fs::directory_entry& f : fs::directory_iterator {path, ec}) {
        list.emplace_back(pathToString(f.path()));
    }

    return list;
}

std::optional<std::string> FileInfo::safeArchiveEntryPath(const std::string& entryName)
{
    if (entryName.find(':') != std::string::npos) {
        return std::nullopt;
    }

    // A backslash is only a separator to fs::path on Windows, but setFile() converts it into a
    // forward slash on every platform, so the separators must be unified before decomposition.
    std::string normalized = entryName;
    std::ranges::replace(normalized, '\\', '/');

    // Leading separators are stripped rather than rejected: the FEM code this was written to
    // address starts *every* path with a slash. They have to go before fs::path sees the
    // name.
    normalized.erase(0, normalized.find_first_not_of('/'));

    fs::path result;
    for (const fs::path& component : fs::path(normalized).relative_path()) {
        if (component == "..") {
            return std::nullopt;
        }
        if (component.empty() || component == ".") {
            continue;
        }
        result /= component;
    }

    if (result.empty()) {
        return std::nullopt;
    }

    return result.generic_string();
}

std::optional<std::string> FileInfo::getSymlinkTarget()
{
    fs::path path = stringToPath(FileName);
    if (isSymlink()) {
        std::error_code ec;
        fs::path target = fs::read_symlink(path, ec);
        if (!ec) {
            return pathToString(target);
        }
    }
    return std::nullopt;
}

std::optional<std::string> FileInfo::getCannonicalPath()
{
    try {
        fs::path path = stringToPath(FileName);
        return pathToString(fs::canonical(path));
    }
    catch (const fs::filesystem_error& e) {
        std::clog << e.what() << '\n';
        return std::nullopt;
    }
}
