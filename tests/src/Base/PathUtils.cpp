// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

#include <Base/PathUtils.h>
#include <Base/Uuid.h>
#include <FCConfig.h>

#if defined(FC_OS_WIN32)
# include <windows.h>
#endif

namespace fs = std::filesystem;

class PathUtilsTest: public ::testing::Test
{
protected:
    void SetUp() override
    {
        _dir = fs::canonical(fs::temp_directory_path())
            / ("path_utils_test-" + Base::Uuid::createUuid());
        fs::create_directories(_dir / "target");
        std::ofstream(_dir / "target" / "file") << "x";
    }

    void TearDown() override
    {
        fs::remove_all(_dir);
    }

    fs::path _dir;
};

TEST_F(PathUtilsTest, canonicalIfExistsResolvesSymlinks)
{
    std::error_code error;
    fs::create_directory_symlink("target", _dir / "relative", error);
    if (error) {
        GTEST_SKIP() << "Can't create symlinks: " << error.message();
    }
    fs::create_directory_symlink(_dir / "relative", _dir / "absolute");

    EXPECT_EQ(Base::canonicalIfExists(_dir / "relative" / "file"), _dir / "target" / "file");
    EXPECT_EQ(Base::canonicalIfExists(_dir / "absolute" / "file"), _dir / "target" / "file");
}

TEST_F(PathUtilsTest, canonicalIfExistsKeepsMissingPath)
{
    const fs::path missing = _dir / "missing" / ".." / "file";
    EXPECT_EQ(Base::canonicalIfExists(missing), missing);
}

TEST_F(PathUtilsTest, absolutePathIsNormalized)
{
    EXPECT_EQ(Base::absolutePath(_dir / "a" / ".." / "b"), _dir / "b");
    EXPECT_EQ(Base::absolutePath("b"), fs::current_path() / "b");
}

#if !defined(FC_OS_WIN32)
TEST_F(PathUtilsTest, isHiddenByLeadingDot)
{
    EXPECT_TRUE(Base::isHidden(_dir / ".hidden"));
    EXPECT_TRUE(Base::isHidden(_dir / ".hidden/"));
    EXPECT_FALSE(Base::isHidden(_dir / ".hidden" / "visible"));
    EXPECT_FALSE(Base::isHidden(_dir / "visible.txt"));
}
#else
TEST_F(PathUtilsTest, isHiddenByAttribute)
{
    fs::create_directory(_dir / ".dotted");
    fs::create_directory(_dir / "hidden");
    SetFileAttributesW((_dir / "hidden").c_str(), FILE_ATTRIBUTE_HIDDEN);

    EXPECT_FALSE(Base::isHidden(_dir / ".dotted"));
    EXPECT_TRUE(Base::isHidden(_dir / "hidden"));
    EXPECT_FALSE(Base::isHidden(_dir / "missing"));
}
#endif

#if defined(FC_OS_WIN32)
TEST_F(PathUtilsTest, canonicalIfExistsKeepsSpelling)
{
    const fs::path path = _dir / "TARGET" / "file";
    EXPECT_EQ(Base::canonicalIfExists(path), path);
}

TEST_F(PathUtilsTest, driveLetterIsUpperCased)
{
    EXPECT_EQ(Base::absolutePath(L"c:\\dir").native(), L"C:\\dir");
}

TEST_F(PathUtilsTest, serverNameIsKept)
{
    const fs::path path(L"//server/share/dir/../file");
    EXPECT_TRUE(Base::isAbsolute(path));
    EXPECT_EQ(Base::lexicallyNormal(path).native(), L"\\\\server\\share\\file");
    EXPECT_EQ(Base::absolutePath(path).native(), L"\\\\server\\share\\file");
    EXPECT_EQ(Base::pathToGenericUtf8(Base::absolutePath(path)), "//server/share/file");
    EXPECT_EQ(Base::lexicallyRelative(L"\\\\server\\share\\a", L"\\\\SERVER\\share\\b"), L"..\\a");
    EXPECT_TRUE(Base::lexicallyRelative(L"\\\\server\\share\\a", L"\\\\other\\share").empty());
    EXPECT_TRUE(Base::lexicallyRelative(L"\\\\server\\share\\a", L"C:\\share").empty());
}
#elif defined(FC_OS_MACOSX)
TEST_F(PathUtilsTest, canonicalIfExistsComposesNames)
{
    fs::create_directory(_dir / "Vy\xCC\x81kresy");  // y + combining acute accent
    EXPECT_EQ(
        Base::canonicalIfExists(_dir / "Vy\xCC\x81kresy").native(),
        (_dir / "V\xC3\xBDkresy").native()
    );
}
#endif
