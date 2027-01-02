// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
// SPDX-FileNotice: Part of the FreeCAD project.

#include <gtest/gtest.h>

#include <FCConfig.h>

#include <Base/CrashReporter/ModuleFile.h>
#include <Base/CrashReporter/Reader.h>
#include <Base/FileInfo.h>
#include <Base/Version.h>
#include <src/TempDirectory.h>

#include <chrono>
#include <cstdlib>
#include <cstring>  // IWYU pragma: keep
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

using namespace Base::CrashReporter;

// NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers,concurrency-mt-unsafe)

namespace
{

/// Write a value at an offset, growing the buffer if necessary
template<typename T>
void put(std::vector<char>& buffer, std::size_t offset, T value)
{
    if (buffer.size() < offset + sizeof(T)) {
        buffer.resize(offset + sizeof(T));
    }
    std::memcpy(buffer.data() + offset, &value, sizeof(T));
}

void putBytes(std::vector<char>& buffer, std::size_t offset, std::string_view bytes)
{
    if (buffer.size() < offset + bytes.size()) {
        buffer.resize(offset + bytes.size());
    }
    std::memcpy(buffer.data() + offset, bytes.data(), bytes.size());
}

void putBigEndian(std::vector<char>& buffer, std::size_t offset, std::uint32_t value)
{
    for (std::size_t i = 0; i < 4; ++i) {
        put(buffer, offset + i, static_cast<char>((value >> (24U - (8U * i))) & 0xFFU));
    }
}

/// Sixteen bytes that are easy to recognize: 00 11 22 .. FF
std::string idBytes()
{
    std::string bytes;
    for (int i = 0; i < 16; ++i) {
        bytes += static_cast<char>(i * 0x11);
    }
    return bytes;
}

constexpr std::uint64_t peBase = 0x180000000;
constexpr std::uint64_t peSize = 0x5000;
constexpr auto peDebugID = "33221100-5544-7766-8899-aabbccddeeff-1a";
constexpr auto peCodeID = "0ABCDEF05000";

/// A DLL with a single section, that contains nothing except the debug directory
std::vector<char> createPE()
{
    std::vector<char> file;
    putBytes(file, 0, "MZ");
    put<std::uint32_t>(file, 60, 0x80);
    putBytes(file, 0x80, std::string_view {"PE\0\0", 4});
    put<std::uint16_t>(file, 0x80 + 6, 1);           // Number of sections
    put<std::uint32_t>(file, 0x80 + 8, 0x0ABCDEF0);  // Timestamp
    put<std::uint16_t>(file, 0x80 + 20, 240);        // Size of the optional header
    put<std::uint16_t>(file, 0x98, 0x20B);           // 64-bit
    put<std::uint64_t>(file, 0x98 + 24, peBase);
    put<std::uint32_t>(file, 0x98 + 56, peSize);
    put<std::uint32_t>(file, 0x98 + 108, 16);      // Number of data directories
    put<std::uint32_t>(file, 0x98 + 160, 0x1010);  // Debug directory
    put<std::uint32_t>(file, 0x98 + 164, 2 * 28);
    const std::size_t section = 0x98 + 240;
    put<std::uint32_t>(file, section + 12, 0x1000);  // Address
    put<std::uint32_t>(file, section + 16, 0x200);   // Size in the file
    put<std::uint32_t>(file, section + 20, 0x400);   // Offset in the file
    put<std::uint32_t>(file, 0x410 + 12, 13);        // A debug entry of some other type
    put<std::uint32_t>(file, 0x410 + 28 + 12, 2);    // The CodeView entry
    put<std::uint32_t>(file, 0x410 + 28 + 24, 0x500);
    putBytes(file, 0x500, "RSDS");
    putBytes(file, 0x504, idBytes());
    put<std::uint32_t>(file, 0x514, 0x1A);  // Age
    putBytes(file, 0x518, std::string_view {"C:\\Users\\someone\\module.pdb\0", 28});
    file.resize(0x600);
    return file;
}

constexpr std::uint64_t elfSize = 0x2800;
constexpr auto elfDebugID = "00112233445566778899aabbccddeeff01020304";

/// A shared library with two loaded segments, and two notes
std::vector<char> createELF(std::uint64_t base = 0)
{
    std::vector<char> file;
    putBytes(
        file,
        0,
        "\x7F"
        "ELF"
        "\x02\x01\x01"
    );
    put<std::uint64_t>(file, 32, 64);  // Program headers
    put<std::uint16_t>(file, 54, 56);
    put<std::uint16_t>(file, 56, 3);

    const auto putSegment = [&file](
                                std::size_t index,
                                std::uint32_t type,
                                std::uint64_t offset,
                                std::uint64_t address,
                                std::uint64_t fileSize,
                                std::uint64_t memorySize,
                                std::uint64_t alignment
                            ) {
        const std::size_t segment = 64 + (index * 56);
        put(file, segment, type);
        put(file, segment + 8, offset);
        put(file, segment + 16, address);
        put(file, segment + 32, fileSize);
        put(file, segment + 40, memorySize);
        put(file, segment + 48, alignment);
    };
    putSegment(0, 1, 0, base, 0x400, 0x1000, 0x1000);
    putSegment(1, 1, 0x400, base + 0x2000, 0x100, 0x800, 0x1000);
    putSegment(2, 4, 0x300, base + 0x300, 24 + 36, 24 + 36, 4);

    // An unrelated note whose name has to be padded, then the build ID
    put<std::uint32_t>(file, 0x300, 3);
    put<std::uint32_t>(file, 0x304, 8);
    put<std::uint32_t>(file, 0x308, 3);
    putBytes(file, 0x30C, "Go");
    put<std::uint32_t>(file, 0x318, 4);
    put<std::uint32_t>(file, 0x31C, 20);
    put<std::uint32_t>(file, 0x320, 3);
    putBytes(file, 0x324, "GNU");
    putBytes(file, 0x328, idBytes() + "\x01\x02\x03\x04");
    file.resize(0x500);
    return file;
}

constexpr std::uint64_t machOBase = 0x100000000;
constexpr std::uint64_t machOSize = 0x8000;
constexpr auto machODebugID = "00112233-4455-6677-8899-aabbccddeeff";

std::vector<char> createMachO()
{
    std::vector<char> file;
    put<std::uint32_t>(file, 0, 0xFEEDFACF);
    put<std::uint32_t>(file, 16, 3);  // Number of commands
    put<std::uint32_t>(file, 20, 72 + 72 + 24);
    put<std::uint32_t>(file, 32, 0x19);
    put<std::uint32_t>(file, 36, 72);
    putBytes(file, 40, "__PAGEZERO");
    put<std::uint64_t>(file, 32 + 32, machOBase);
    put<std::uint32_t>(file, 104, 0x19);
    put<std::uint32_t>(file, 108, 72);
    putBytes(file, 112, "__TEXT");
    put<std::uint64_t>(file, 104 + 24, machOBase);
    put<std::uint64_t>(file, 104 + 32, machOSize);
    put<std::uint32_t>(file, 176, 0x1B);
    put<std::uint32_t>(file, 180, 24);
    putBytes(file, 184, idBytes());
    return file;
}

/// A universal binary with an empty x64 slice, and an arm64 slice created by the function above
std::vector<char> createUniversalMachO()
{
    std::vector<char> file;
    putBigEndian(file, 0, 0xCAFEBABE);
    putBigEndian(file, 4, 2);
    putBigEndian(file, 8, 0x01000007);
    putBigEndian(file, 16, 0x800);
    putBigEndian(file, 28, 0x0100000C);
    putBigEndian(file, 36, 0x1000);
    file.resize(0x1000);
    const auto slice = createMachO();
    file.insert(file.end(), slice.begin(), slice.end());
    return file;
}

}  // namespace

class CrashReporterModulesTests: public testing::Test
{
protected:
    void TearDown() override
    {
        setAppDir("");
    }

    std::string writeFile(const std::string& name, const std::vector<char>& contents)
    {
        const auto path = tempDir.path() / name;
        std::filesystem::create_directories(path.parent_path());
        std::ofstream ofs(path, std::ios::binary);
        ofs.write(contents.data(), static_cast<std::streamsize>(contents.size()));
        return Base::FileInfo::pathToString(path);
    }

    static void setAppDir(const std::string& appDir)
    {
#ifdef FC_OS_WIN32
        _putenv_s("APPDIR", appDir.c_str());
#else
        setenv("APPDIR", appDir.c_str(), 1);
#endif
    }

    /// The parts of a crash report that affect how modules are identified
    struct ReportOptions
    {
        std::string modulePath {};
        OS os = OS::Linux;
        Flags flags = Flags::None;
        std::vector<std::pair<std::uint64_t, std::uint64_t>> frames {};  // Address, module offset
        std::string buildID {Base::FCVersionInfo::RepositoryHash()};
        std::chrono::seconds crashAge {-3600};  // Default to the future, so after the module file
    };

    ParsedCrashReport parseReport(const ReportOptions& options)
    {
        std::vector<char> strings;
        const auto addString = [&strings](const std::string& string) {
            const auto offset = static_cast<std::uint32_t>(strings.size());
            put(strings, offset, static_cast<std::uint16_t>(string.size()));
            putBytes(strings, offset + 2, string);
            return offset;
        };

        Header header;
        header.osID = options.os;
        header.architectureID = Architecture::x64;
        header.flags = options.flags;
        header.timestamp = std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now() - options.crashAge
        );
        header.buildIDStringOffset = addString(options.buildID);
        header.frameCount = static_cast<std::uint32_t>(options.frames.size());
        header.frameTableOffset = sizeof(Header);
        header.stringTableOffset = sizeof(Header) + (header.frameCount * sizeof(Frame));

        const std::uint32_t moduleString = addString(options.modulePath);
        header.fileSize = static_cast<std::uint32_t>(
            header.stringTableOffset + strings.size() + sizeof(Footer)
        );
        std::vector<char> report;
        put(report, 0, header);
        for (std::size_t i = 0; i < options.frames.size(); ++i) {
            Frame frame;
            frame.rawAddress = options.frames.at(i).first;
            frame.moduleOffset = options.frames.at(i).second;
            frame.moduleStringOffset = moduleString;
            put(report, sizeof(Header) + (i * sizeof(Frame)), frame);
        }
        report.insert(report.end(), strings.begin(), strings.end());
        put(report, report.size(), crc32(report));
        return parse(writeFile("report.fcrash", report));
    }

    /// Module identification needs to know which commit was built
    static bool haveRepositoryHash()
    {
        return !std::string(Base::FCVersionInfo::RepositoryHash()).empty();
    }

    tests::TempDirectory tempDir {"crash_reporter_modules"};
};

TEST_F(CrashReporterModulesTests, readsPE)  // NOLINT
{
    const auto info = readModuleFile(writeFile("module.dll", createPE()), Architecture::x64);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info->preferredBase, peBase);
    EXPECT_EQ(info->size, peSize);
    EXPECT_EQ(info->debugID, peDebugID);
    EXPECT_EQ(info->codeID, peCodeID);
}

TEST_F(CrashReporterModulesTests, readsPEWithoutDebugDirectory)  // NOLINT
{
    auto file = createPE();
    put<std::uint32_t>(file, 0x98 + 160, 0);
    const auto info = readModuleFile(writeFile("module.dll", file), Architecture::x64);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info->size, peSize);
    EXPECT_FALSE(info->debugID.has_value());
    EXPECT_EQ(info->codeID, peCodeID);
}

TEST_F(CrashReporterModulesTests, readsELF)  // NOLINT
{
    const auto info = readModuleFile(writeFile("module.so", createELF()), Architecture::x64);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info->preferredBase, 0U);
    EXPECT_EQ(info->size, elfSize);
    EXPECT_EQ(info->debugID, elfDebugID);
    EXPECT_FALSE(info->codeID.has_value());
}

TEST_F(CrashReporterModulesTests, readsELFWithFixedLoadAddress)  // NOLINT
{
    const auto info = readModuleFile(writeFile("program", createELF(0x400000)), Architecture::x64);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info->preferredBase, 0x400000U);
    EXPECT_EQ(info->size, elfSize);
}

TEST_F(CrashReporterModulesTests, readsMachO)  // NOLINT
{
    const auto info = readModuleFile(writeFile("module.dylib", createMachO()), Architecture::x64);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info->preferredBase, machOBase);
    EXPECT_EQ(info->size, machOSize);
    EXPECT_EQ(info->debugID, machODebugID);
    EXPECT_FALSE(info->codeID.has_value());
}

TEST_F(CrashReporterModulesTests, readsMatchingSliceOfUniversalMachO)  // NOLINT
{
    const auto path = writeFile("module.dylib", createUniversalMachO());
    const auto info = readModuleFile(path, Architecture::aarch64);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info->debugID, machODebugID);
    EXPECT_FALSE(readModuleFile(path, Architecture::x64).has_value());
    EXPECT_FALSE(readModuleFile(path, Architecture::None).has_value());
}

TEST_F(CrashReporterModulesTests, rejectsFilesThatAreNotModules)  // NOLINT
{
    EXPECT_FALSE(readModuleFile(writeFile("empty", {}), Architecture::x64).has_value());
    const std::string text {"This is not a module, but it is long enough to be mistaken for one."};
    EXPECT_FALSE(
        readModuleFile(writeFile("text", {text.begin(), text.end()}), Architecture::x64).has_value()
    );
    const auto missing = Base::FileInfo::pathToString(tempDir.path() / "missing");
    EXPECT_FALSE(readModuleFile(missing, Architecture::x64).has_value());
    EXPECT_FALSE(readModuleFile("invalid UTF-8 \xFF\xFE", Architecture::x64).has_value());
}

TEST_F(CrashReporterModulesTests, damagedFilesNeverGiveAWrongID)  // NOLINT
{
    for (const auto& good : {createPE(), createELF(), createMachO()}) {
        const auto expected = readModuleFile(writeFile("good", good), Architecture::x64);
        ASSERT_TRUE(expected.has_value());

        // Cut the file short
        for (std::size_t size = 0; size < good.size(); size += 16) {
            const std::vector<char> damaged(good.begin(), good.begin() + size);
            const auto info = readModuleFile(writeFile("damaged", damaged), Architecture::x64);
            if (info && info->debugID) {
                EXPECT_EQ(info->debugID, expected->debugID) << "truncated to " << size;
            }
        }

        // Replace each of the integers with a huge value: the only requirement is that it doesn't
        // crash, hang, or throw
        for (std::size_t offset = 0; offset + 4 <= good.size(); offset += 4) {
            std::uint32_t original = 0;
            std::memcpy(&original, good.data() + offset, sizeof(original));
            if (original == 0) {
                continue;
            }
            auto damaged = good;
            put<std::uint32_t>(damaged, offset, 0xFFFFFFF0);
            EXPECT_NO_THROW((void)readModuleFile(writeFile("damaged", damaged), Architecture::x64))
                << "damaged at " << offset;
        }
    }
}

TEST_F(CrashReporterModulesTests, detectsChangedFiles)  // NOLINT
{
    const auto path = writeFile("module", createELF());
    const auto now = std::chrono::system_clock::now();
    EXPECT_FALSE(moduleFileChangedSince(path, now + std::chrono::hours(1)));
    EXPECT_TRUE(moduleFileChangedSince(path, now - std::chrono::hours(1)));

    // A package manager installs a new file, but gives it an old modification time
    std::filesystem::last_write_time(
        Base::FileInfo::stringToPath(path),
        std::filesystem::file_time_type::clock::now() - std::chrono::hours(48)
    );
    EXPECT_TRUE(moduleFileChangedSince(path, now - std::chrono::hours(1)));

    EXPECT_TRUE(moduleFileChangedSince(path + ".missing", now + std::chrono::hours(1)));
}

TEST_F(CrashReporterModulesTests, relocatesOnlyAppImagePaths)  // NOLINT
{
    const std::string mount {"/tmp/.mount_FreeCANew456"};
    EXPECT_EQ(
        relocateAppImagePath("/tmp/.mount_FreeCAOld123/usr/lib/libPart.so", mount),
        "/tmp/.mount_FreeCANew456/usr/lib/libPart.so"
    );
    EXPECT_EQ(relocateAppImagePath("/usr/lib/libc.so.6", mount), "/usr/lib/libc.so.6");
    EXPECT_EQ(
        relocateAppImagePath("/tmp/.mount_FreeCAOld123/usr/lib/libPart.so", ""),
        "/tmp/.mount_FreeCAOld123/usr/lib/libPart.so"
    );
    EXPECT_EQ(relocateAppImagePath("/tmp/.mount_FreeCAOld123", mount), "/tmp/.mount_FreeCAOld123");
}

TEST_F(CrashReporterModulesTests, identifiesWindowsModule)  // NOLINT
{
    if (!haveRepositoryHash()) {
        GTEST_SKIP() << "This build doesn't know its commit";
    }
    // On Windows the recorded offsets include the preferred base
    const auto report = parseReport(
        {.modulePath = writeFile("module.dll", createPE()),
         .os = OS::Windows,
         .frames = {{0x7FF812341234, peBase + 0x1234}, {0x7FF812342345, peBase + 0x2345}}}
    );
    ASSERT_EQ(report.modules.size(), 1U);
    const auto& module = report.modules.front();
    EXPECT_EQ(module.name, "module.dll");
    EXPECT_EQ(module.loadAddress, 0x7FF812340000U);
    EXPECT_EQ(module.size, peSize);
    EXPECT_EQ(module.debugID, peDebugID);
    EXPECT_EQ(module.codeID, peCodeID);
}

TEST_F(CrashReporterModulesTests, identifiesFixedAddressModuleFromBothKindsOfCapture)  // NOLINT
{
    if (!haveRepositoryHash()) {
        GTEST_SKIP() << "This build doesn't know its commit";
    }
    // This module isn't relocated, so a signal-safe capture records an offset from zero, while the
    // fallback records an offset from the start of the module
    const auto path = writeFile("program", createELF(0x400000));
    const auto safe = parseReport(
        {.modulePath = path, .flags = Flags::CaptureWasSignalSafe, .frames = {{0x400123, 0x400123}}}
    );
    ASSERT_EQ(safe.modules.size(), 1U);
    EXPECT_EQ(safe.modules.front().loadAddress, 0x400000U);

    const auto fallback = parseReport({.modulePath = path, .frames = {{0x400123, 0x123}}});
    ASSERT_EQ(fallback.modules.size(), 1U);
    EXPECT_EQ(fallback.modules.front().loadAddress, 0x400000U);
}

TEST_F(CrashReporterModulesTests, findsModuleInRemountedAppImage)  // NOLINT
{
    if (!haveRepositoryHash()) {
        GTEST_SKIP() << "This build doesn't know its commit";
    }
    writeFile(".mount_FreeCANew456/usr/lib/libPart.so", createELF());
    setAppDir(tempDir.string() + "/.mount_FreeCANew456");
    const auto report = parseReport(
        {.modulePath = "/tmp/.mount_FreeCAOld123/usr/lib/libPart.so",
         .frames = {{0x7F0000000123, 0x123}}}
    );
    ASSERT_EQ(report.modules.size(), 1U);
    EXPECT_EQ(report.modules.front().name, "libPart.so");
    EXPECT_EQ(report.modules.front().debugID, elfDebugID);
}

TEST_F(CrashReporterModulesTests, omitsModulesThatCannotBeTrusted)  // NOLINT
{
    const std::string path = writeFile("module.so", createELF());
    const ReportOptions good {.modulePath = path, .frames = {{0x7F0000000123, 0x123}}};
    if (haveRepositoryHash()) {
        ASSERT_EQ(parseReport(good).modules.size(), 1U);
    }

    auto differentBuild = good;
    differentBuild.buildID = "0123456789012345678901234567890123456789";
    EXPECT_TRUE(parseReport(differentBuild).modules.empty());

    auto unknownBuild = good;
    unknownBuild.buildID = "";
    EXPECT_TRUE(parseReport(unknownBuild).modules.empty());

    auto changedFile = good;
    changedFile.crashAge = std::chrono::hours(1);
    EXPECT_TRUE(parseReport(changedFile).modules.empty());

    auto missingFile = good;
    missingFile.modulePath += ".missing";
    EXPECT_TRUE(parseReport(missingFile).modules.empty());

    auto beyondEnd = good;
    beyondEnd.frames = {{0x7F0000000123, 0x123}, {0x7F0000000000 + elfSize, elfSize}};
    EXPECT_TRUE(parseReport(beyondEnd).modules.empty());

    auto disagreeing = good;
    disagreeing.frames = {{0x7F0000000123, 0x123}, {0x7F0000005123, 0x123}};
    EXPECT_TRUE(parseReport(disagreeing).modules.empty());

    auto misaligned = good;
    misaligned.frames = {{0x7F0000000123, 0x122}};
    EXPECT_TRUE(parseReport(misaligned).modules.empty());

    // The frames themselves are always kept
    EXPECT_EQ(parseReport(missingFile).stackFrames.size(), 1U);
}

// NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers,concurrency-mt-unsafe)
