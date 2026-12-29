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

#include "ModuleFile.h"

#include <FCConfig.h>

#include <Base/FileInfo.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>  // IWYU pragma: keep
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <limits>
#include <span>
#include <string_view>
#include <type_traits>
#include <vector>

#include <sys/stat.h>
#include <sys/types.h>

using namespace Base::CrashReporter;

// The layouts of these file formats are fixed by their specifications, so the code below refers to
// fields by their documented offsets. That avoids needing each platform's own headers, and allows
// all three formats to be tested on every platform.
// NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)

namespace
{

/// Bounds-checked random access to a file
class BinaryFile
{
public:
    explicit BinaryFile(const std::filesystem::path& path)
        : stream(path, std::ios::binary)
    {}

    [[nodiscard]] std::optional<std::vector<char>> block(std::uint64_t offset, std::uint64_t size)
    {
        // Nothing we need is anywhere near this large, so anything bigger means a corrupt file
        constexpr std::uint64_t maxBlockSize = 1U << 20;
        constexpr auto maxOffset = static_cast<std::uint64_t>(
            std::numeric_limits<std::streamoff>::max()
        );
        if (size > maxBlockSize || offset > maxOffset) {
            return std::nullopt;
        }
        std::vector<char> data(size);
        stream.clear();
        stream.seekg(static_cast<std::streamoff>(offset));
        stream.read(data.data(), static_cast<std::streamsize>(size));
        if (!stream) {
            return std::nullopt;
        }
        return data;
    }

private:
    std::ifstream stream;
};

/// Read a value out of a block of data. Out-of-range reads give zero, which none of the callers
/// below mistake for valid data.
template<typename T>
[[nodiscard]] T get(std::span<const char> data, std::size_t offset)
{
    static_assert(std::is_trivially_copyable_v<T>);
    T value {};
    if (offset <= data.size() && sizeof(T) <= data.size() - offset) {
        std::memcpy(&value, data.subspan(offset).data(), sizeof(T));
    }
    return value;
}

[[nodiscard]] std::string toHex(std::span<const char> bytes)
{
    std::string result;
    result.reserve(bytes.size() * 2);
    for (const char byte : bytes) {
        result += std::format("{:02x}", static_cast<unsigned char>(byte));
    }
    return result;
}

/// Format 16 bytes as 8-4-4-4-12 hex digits
[[nodiscard]] std::string toUUID(std::span<const char> bytes)
{
    std::string hex = toHex(bytes);
    for (const std::size_t position : {20, 16, 12, 8}) {
        hex.insert(position, 1, '-');
    }
    return hex;
}

// Reference: https://learn.microsoft.com/en-us/windows/win32/debug/pe-format
[[nodiscard]] std::optional<ModuleFileInfo> readPE(BinaryFile& file)
{
    const auto dosHeader = file.block(0, 64);
    if (!dosHeader) {
        return std::nullopt;
    }
    const std::uint64_t peOffset = get<std::uint32_t>(*dosHeader, 60);

    // The signature and COFF header, then the optional header up to the end of the debug directory
    constexpr std::size_t optionalHeader = 24;
    const auto headers = file.block(peOffset, optionalHeader + 168);
    constexpr std::uint32_t peSignature = 0x00004550;  // "PE\0\0"
    constexpr std::uint16_t pe32PlusMagic = 0x20B;     // 64-bit
    if (!headers || get<std::uint32_t>(*headers, 0) != peSignature
        || get<std::uint16_t>(*headers, optionalHeader) != pe32PlusMagic) {
        return std::nullopt;
    }

    const auto sectionCount = get<std::uint16_t>(*headers, 6);
    const auto timestamp = get<std::uint32_t>(*headers, 8);
    const auto optionalHeaderSize = get<std::uint16_t>(*headers, 20);

    ModuleFileInfo info;
    info.preferredBase = get<std::uint64_t>(*headers, optionalHeader + 24);
    info.size = get<std::uint32_t>(*headers, optionalHeader + 56);
    info.codeID = std::format("{:08X}{:x}", timestamp, info.size);

    constexpr std::uint32_t debugDirectoryIndex = 6;
    if (get<std::uint32_t>(*headers, optionalHeader + 108) <= debugDirectoryIndex) {
        return info;
    }
    const auto debugAddress = get<std::uint32_t>(*headers, optionalHeader + 160);
    const auto debugSize = get<std::uint32_t>(*headers, optionalHeader + 164);
    if (debugAddress == 0) {
        return info;
    }

    // Find which section contains the debug directory, to convert its address to a file offset
    constexpr std::size_t sectionHeaderSize = 40;
    const auto sections = file.block(
        peOffset + optionalHeader + optionalHeaderSize,
        sectionCount * sectionHeaderSize
    );
    if (!sections) {
        return info;
    }
    std::optional<std::vector<char>> directory;
    for (std::size_t i = 0; i < sectionCount; ++i) {
        const auto section = std::span(*sections).subspan(i * sectionHeaderSize, sectionHeaderSize);
        const auto sectionAddress = get<std::uint32_t>(section, 12);
        const auto rawSize = get<std::uint32_t>(section, 16);
        const auto rawOffset = get<std::uint32_t>(section, 20);
        if (debugAddress >= sectionAddress && debugAddress - sectionAddress < rawSize) {
            directory
                = file.block(std::uint64_t {rawOffset} + (debugAddress - sectionAddress), debugSize);
            break;
        }
    }
    if (!directory) {
        return info;
    }

    constexpr std::size_t debugEntrySize = 28;
    for (std::size_t entry = 0; entry + debugEntrySize <= directory->size(); entry += debugEntrySize) {
        constexpr std::uint32_t codeViewType = 2;
        constexpr std::uint32_t codeViewSignature = 0x53445352;  // "RSDS"
        if (get<std::uint32_t>(*directory, entry + 12) != codeViewType) {
            continue;
        }
        // Only read the ID: it is followed by the full path to the PDB file on the build machine
        const auto codeView = file.block(get<std::uint32_t>(*directory, entry + 24), 24);
        if (!codeView || get<std::uint32_t>(*codeView, 0) != codeViewSignature) {
            continue;
        }
        // The first three components of a GUID are stored as little-endian integers
        std::array<char, 16> guid {};
        std::ranges::copy(std::span(*codeView).subspan(4, 16), guid.begin());
        std::reverse(guid.begin(), guid.begin() + 4);
        std::reverse(guid.begin() + 4, guid.begin() + 6);
        std::reverse(guid.begin() + 6, guid.begin() + 8);
        info.debugID = std::format("{}-{:x}", toUUID(guid), get<std::uint32_t>(*codeView, 20));
        break;
    }
    return info;
}

/// Look for the linker's unique ID in the contents of an ELF note segment
[[nodiscard]] std::optional<std::string> findBuildID(std::span<const char> notes, std::size_t alignment)
{
    constexpr std::size_t noteHeaderSize = 12;
    const auto align = [alignment](std::size_t value) {
        return (value + alignment - 1) / alignment * alignment;
    };

    std::size_t position = 0;
    while (position + noteHeaderSize <= notes.size()) {
        const std::size_t nameSize = get<std::uint32_t>(notes, position);
        const std::size_t descriptionSize = get<std::uint32_t>(notes, position + 4);
        const auto type = get<std::uint32_t>(notes, position + 8);
        const std::size_t name = position + noteHeaderSize;
        const std::size_t description = align(name + nameSize);
        if (nameSize > notes.size() || descriptionSize > notes.size()
            || description + descriptionSize > notes.size()) {
            return std::nullopt;
        }
        constexpr std::uint32_t buildIDType = 3;  // NT_GNU_BUILD_ID
        constexpr std::string_view gnu {"GNU\0", 4};
        if (type == buildIDType && descriptionSize > 0
            && std::string_view {notes.subspan(name, nameSize).data(), nameSize} == gnu) {
            return toHex(notes.subspan(description, descriptionSize));
        }
        position = align(description + descriptionSize);
    }
    return std::nullopt;
}

// Reference: https://refspecs.linuxfoundation.org/elf/gabi4+/contents.html
[[nodiscard]] std::optional<ModuleFileInfo> readELF(BinaryFile& file)
{
    const auto header = file.block(0, 64);
    constexpr char class64 = 2;
    constexpr char littleEndian = 1;
    if (!header || get<char>(*header, 4) != class64 || get<char>(*header, 5) != littleEndian) {
        return std::nullopt;
    }

    constexpr std::size_t programHeaderSize = 56;
    const auto programHeaderOffset = get<std::uint64_t>(*header, 32);
    const std::size_t programHeaderCount = get<std::uint16_t>(*header, 56);
    if (get<std::uint16_t>(*header, 54) != programHeaderSize) {
        return std::nullopt;
    }
    const auto programHeaders = file.block(programHeaderOffset, programHeaderCount * programHeaderSize);
    if (!programHeaders) {
        return std::nullopt;
    }

    ModuleFileInfo info;
    std::uint64_t start = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t end = 0;
    for (std::size_t i = 0; i < programHeaderCount; ++i) {
        const auto segment
            = std::span(*programHeaders).subspan(i * programHeaderSize, programHeaderSize);
        constexpr std::uint32_t loadType = 1;
        constexpr std::uint32_t noteType = 4;
        const auto type = get<std::uint32_t>(segment, 0);
        const auto offset = get<std::uint64_t>(segment, 8);
        const auto address = get<std::uint64_t>(segment, 16);
        const auto fileSize = get<std::uint64_t>(segment, 32);
        const auto memorySize = get<std::uint64_t>(segment, 40);
        const auto alignment = get<std::uint64_t>(segment, 48);
        if (type == loadType) {
            start = std::min(start, address);
            end = std::max(end, address + memorySize);
        }
        else if (type == noteType && !info.debugID) {
            if (const auto notes = file.block(offset, fileSize)) {
                info.debugID = findBuildID(*notes, alignment == 8 ? 8 : 4);
            }
        }
    }
    if (end <= start) {
        return std::nullopt;
    }
    info.preferredBase = start;
    info.size = end - start;
    return info;
}

/// The Mach-O CPU type constant for an architecture
[[nodiscard]] std::optional<std::uint32_t> machOCPUType(Architecture architecture)
{
    switch (architecture) {
        case Architecture::x64:
            return 0x01000007;
        case Architecture::aarch64:
            return 0x0100000C;
        default:
            return std::nullopt;
    }
}

constexpr std::uint32_t machOMagic = 0xFEEDFACF;
constexpr std::uint32_t machOUniversalMagic = 0xCAFEBABE;  // Always stored big-endian

/// The headers of a universal binary are big-endian, unlike everything else we read
[[nodiscard]] std::uint32_t getBigEndian(std::span<const char> data, std::size_t offset)
{
    std::array<unsigned char, 4> bytes {};
    bytes = get<std::array<unsigned char, 4>>(data, offset);
    return (std::uint32_t {bytes[0]} << 24U) | (std::uint32_t {bytes[1]} << 16U)
        | (std::uint32_t {bytes[2]} << 8U) | std::uint32_t {bytes[3]};
}

// Reference: <mach-o/loader.h> and <mach-o/fat.h>
[[nodiscard]] std::optional<ModuleFileInfo> readMachO(BinaryFile& file, std::uint64_t start)
{
    constexpr std::size_t headerSize = 32;
    const auto header = file.block(start, headerSize);
    if (!header || get<std::uint32_t>(*header, 0) != machOMagic) {
        return std::nullopt;
    }
    const auto commandCount = get<std::uint32_t>(*header, 16);
    const auto commands = file.block(start + headerSize, get<std::uint32_t>(*header, 20));
    if (!commands) {
        return std::nullopt;
    }

    ModuleFileInfo info;
    bool foundText = false;
    std::size_t position = 0;
    for (std::uint32_t i = 0; i < commandCount; ++i) {
        const auto type = get<std::uint32_t>(*commands, position);
        const std::size_t size = get<std::uint32_t>(*commands, position + 4);
        if (size < 8 || size > commands->size() - position) {
            break;
        }
        const auto command = std::span(*commands).subspan(position, size);
        constexpr std::uint32_t segment64 = 0x19;
        constexpr std::uint32_t uuid = 0x1B;
        if (type == segment64 && size >= 72) {
            constexpr std::string_view textName {"__TEXT\0", 7};
            if (std::string_view {command.subspan(8, textName.size()).data(), textName.size()}
                == textName) {
                info.preferredBase = get<std::uint64_t>(command, 24);
                info.size = get<std::uint64_t>(command, 32);
                foundText = true;
            }
        }
        else if (type == uuid && size >= 24) {
            info.debugID = toUUID(command.subspan(8, 16));
        }
        position += size;
    }
    return foundText ? std::make_optional(info) : std::nullopt;
}

[[nodiscard]] std::optional<ModuleFileInfo> readUniversalMachO(BinaryFile& file, Architecture architecture)
{
    const auto cpuType = machOCPUType(architecture);
    const auto header = file.block(0, 8);
    if (!cpuType || !header) {
        return std::nullopt;
    }
    // Java class files share this magic number, but store a much larger number here
    constexpr std::uint32_t maxSlices = 16;
    constexpr std::size_t sliceSize = 20;
    const auto sliceCount = getBigEndian(*header, 4);
    if (sliceCount > maxSlices) {
        return std::nullopt;
    }
    const auto slices = file.block(8, sliceCount * sliceSize);
    if (!slices) {
        return std::nullopt;
    }
    for (std::size_t i = 0; i < sliceCount; ++i) {
        if (getBigEndian(*slices, i * sliceSize) == *cpuType) {
            return readMachO(file, getBigEndian(*slices, (i * sliceSize) + 8));
        }
    }
    return std::nullopt;
}

}  // namespace

std::optional<ModuleFileInfo> Base::CrashReporter::readModuleFile(
    const std::string& path,
    Architecture architecture
)
{
    try {
        BinaryFile file(FileInfo::stringToPath(path));
        const auto magic = file.block(0, 4);
        if (!magic) {
            return std::nullopt;
        }
        if (std::string_view {magic->data(), 2} == "MZ") {
            return readPE(file);
        }
        if (std::string_view {magic->data(), 4}
            == "\x7F"
               "ELF") {
            return readELF(file);
        }
        if (get<std::uint32_t>(*magic, 0) == machOMagic) {
            return readMachO(file, 0);
        }
        if (getBigEndian(*magic, 0) == machOUniversalMagic) {
            return readUniversalMachO(file, architecture);
        }
    }
    catch (const std::exception&) {
        // For example, a path that isn't valid UTF-8. Not knowing the identity of a module is
        // never a reason to lose the rest of the crash report.
    }
    return std::nullopt;
}

bool Base::CrashReporter::moduleFileChangedSince(
    const std::string& path,
    std::chrono::system_clock::time_point when
)
{
    try {
        const auto nativePath = FileInfo::stringToPath(path);
#ifdef FC_OS_WIN32
        struct _stat64 status {};
        if (_wstat64(nativePath.c_str(), &status) != 0) {
            return true;
        }
#else
        struct stat status {};
        if (stat(nativePath.c_str(), &status) != 0) {
            return true;
        }
#endif
        // st_ctime is the creation time on Windows, and the metadata change time everywhere else
        const auto newest = std::max(status.st_mtime, status.st_ctime);
        return std::chrono::system_clock::from_time_t(newest) > when;
    }
    catch (const std::exception&) {
        return true;
    }
}

std::string Base::CrashReporter::relocateAppImagePath(
    const std::string& path,
    const std::string& currentMountPoint
)
{
    // The AppImage runtime names its mount points ".mount_", then part of the AppImage's filename,
    // then some random characters.
    constexpr std::string_view mountPrefix {"/.mount_"};
    const auto mount = path.find(mountPrefix);
    if (currentMountPoint.empty() || mount == std::string::npos) {
        return path;
    }
    const auto endOfMount = path.find('/', mount + mountPrefix.size());
    if (endOfMount == std::string::npos) {
        return path;
    }
    return currentMountPoint + path.substr(endOfMount);
}

// NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
