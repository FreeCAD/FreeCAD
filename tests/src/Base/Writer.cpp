// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <algorithm>
#include <cerrno>
#include <filesystem>
#include <sstream>

#include <FCConfig.h>

#include "Base/Exception.h"
#include "Base/Uuid.h"
#include "Base/Writer.h"

// Writer is designed to be a base class, so for testing we actually instantiate a StringWriter,
// which is derived from it

class WriterTest: public ::testing::Test
{
protected:
    // void SetUp() override {}

    // void TearDown() override {}
protected:
    Base::StringWriter _writer;
};

TEST_F(WriterTest, insertTextSimple)
{
    // Arrange
    std::string testTextData {"Simple ASCII data"};
    std::string expectedResult {"<![CDATA[" + testTextData + "]]>"};

    // Act
    _writer.insertText(testTextData);

    // Assert
    EXPECT_EQ(expectedResult, _writer.getString());
}

/// If the data happens to actually include an XML CDATA close marker, that needs to be "escaped" --
/// this is done by breaking it up into two separate CDATA sections, splitting apart the marker.
TEST_F(WriterTest, insertTextNeedsEscape)
{
    // Arrange
    std::string testDataA {"ASCII data with a close marker in it, like so: ]]"};
    std::string testDataB {"> "};
    std::string expectedResult {"<![CDATA[" + testDataA + "]]><![CDATA[" + testDataB + "]]>"};

    // Act
    _writer.insertText(testDataA + testDataB);

    // Assert
    EXPECT_EQ(expectedResult, _writer.getString());
}

TEST_F(WriterTest, insertNonAsciiData)
{
    // Arrange
    std::string testData {"\x01\x02\x03\x04\u0001F450😀"};
    std::string expectedResult {"<![CDATA[" + testData + "]]>"};

    // Act
    _writer.insertText(testData);

    // Assert
    EXPECT_EQ(expectedResult, _writer.getString());
}

TEST_F(WriterTest, beginCharStream)
{
    // Arrange & Act
    auto& checkStream {_writer.beginCharStream()};

    // Assert
    EXPECT_TRUE(checkStream.good());
}

TEST_F(WriterTest, beginCharStreamTwice)
{
    // Arrange
    _writer.beginCharStream();

    // Act & Assert
    EXPECT_THROW(_writer.beginCharStream(), Base::RuntimeError);
}

TEST_F(WriterTest, endCharStream)
{
    // Arrange
    _writer.beginCharStream();

    // Act
    _writer.endCharStream();

    // Assert
    EXPECT_EQ("<![CDATA[]]>", _writer.getString());
}

TEST_F(WriterTest, endCharStreamTwice)
{
    // Arrange
    _writer.beginCharStream();
    _writer.endCharStream();

    // Act
    _writer.endCharStream();  // Doesn't throw, or do anything at all

    // Assert
    EXPECT_EQ("<![CDATA[]]>", _writer.getString());
}

TEST_F(WriterTest, charStream)
{
    // Arrange
    auto& streamA {_writer.beginCharStream()};

    // Act
    auto& streamB {_writer.charStream()};

    // Assert
    EXPECT_EQ(&streamA, &streamB);
}

TEST_F(WriterTest, charStreamBase64Encoded)
{
    // Arrange
    _writer.beginCharStream(Base::CharStreamFormat::Base64Encoded);
    std::string data {"FreeCAD rocks! 🪨🪨🪨"};

    // Act
    _writer.charStream() << data;
    _writer.endCharStream();

    // Assert
    // Conversion done using https://www.base64encode.org for testing purposes
    EXPECT_EQ(std::string("RnJlZUNBRCByb2NrcyEg8J+qqPCfqqjwn6qo\n"), _writer.getString());
}

/// A buffer that has no space left after the given number of bytes
class LimitedBuffer: public std::stringbuf
{
public:
    explicit LimitedBuffer(std::streamsize limit)
        : _available(limit)
    {}

protected:
    std::streamsize xsputn(const char* data, std::streamsize count) override
    {
        const std::streamsize written = std::stringbuf::xsputn(data, std::min(count, _available));
        _available -= written;
        return written;
    }

private:
    std::streamsize _available;
};

static bool isBadAfterWritingArchive(std::streamsize limit)
{
    LimitedBuffer buffer(limit);
    std::ostream stream(&buffer);
    Base::ZipWriter writer(stream);
    writer.putNextEntry("Document.xml");
    writer.Stream() << "Some content";
    writer.close();
    return writer.isBad();
}

TEST(ZipWriterTest, closeReportsMissingSpace)
{
    // The local header takes 42 bytes, so space runs out in the header, in the data and in the
    // central directory
    EXPECT_TRUE(isBadAfterWritingArchive(10));
    EXPECT_TRUE(isBadAfterWritingArchive(45));
    EXPECT_TRUE(isBadAfterWritingArchive(110));
}

#if defined(FC_OS_LINUX)
TEST(ZipWriterTest, closeReportsFullDevice)
{
    if (!std::filesystem::exists("/dev/full")) {
        GTEST_SKIP() << "/dev/full is unavailable";
    }
    Base::ZipWriter writer("/dev/full");
    writer.putNextEntry("Document.xml");
    writer.Stream() << "Some content";
    writer.close();
    EXPECT_TRUE(writer.isBad());
}
#endif

TEST(ZipWriterTest, closeReportsFileWhichCannotBeOpened)
{
    Base::ZipWriter writer("");
    writer.putNextEntry("Document.xml");
    writer.Stream() << "Some content";
    writer.close();
    EXPECT_TRUE(writer.isBad());
}

TEST(ZipWriterTest, closeSucceedsWritingFile)
{
    const auto path = std::filesystem::temp_directory_path()
        / ("ZipWriterTest-" + Base::Uuid::createUuid() + ".zip");
    {
        Base::ZipWriter writer(path.string().c_str());
        writer.putNextEntry("Document.xml");
        writer.Stream() << "Some content";
        writer.close();
        EXPECT_FALSE(writer.isBad());
    }
    EXPECT_GT(std::filesystem::file_size(path), 42U);
    std::filesystem::remove(path);
}

/// A buffer which fails to go back, as a file does when its buffered data can't be flushed
class NoWayBackBuffer: public std::stringbuf
{
protected:
    pos_type seekpos(pos_type pos, std::ios_base::openmode which) override
    {
        const pos_type current = std::stringbuf::seekoff(0, std::ios_base::cur, which);
        return pos < current ? pos_type(off_type(-1)) : std::stringbuf::seekpos(pos, which);
    }
};

TEST(ZipWriterTest, closeReportsFailedSeek)
{
    // zipios seeks back to complete the header of an entry and writes nothing if that fails
    NoWayBackBuffer buffer;
    std::ostream stream(&buffer);
    Base::ZipWriter writer(stream);
    writer.putNextEntry("Document.xml");
    writer.Stream() << "Some content";
    writer.close();
    EXPECT_TRUE(writer.isBad());
}

TEST(ZipWriterTest, staleErrnoIsNoError)
{
    std::stringstream stream;
    Base::ZipWriter writer(stream);

    // Left behind by an unrelated call
    errno = EACCES;
    writer.putNextEntry("Document.xml");
    writer.insertText("Some content");
    errno = ENOSPC;
    writer.putNextEntry("Other.xml");
    errno = 0;

    EXPECT_FALSE(writer.hasErrors());
}

TEST(ZipWriterTest, missingSpaceIsAnError)
{
    LimitedBuffer buffer(10);
    std::ostream stream(&buffer);
    Base::ZipWriter writer(stream);

    writer.putNextEntry("Document.xml");
    writer.putNextEntry("Other.xml");

    ASSERT_TRUE(writer.hasErrors());
    EXPECT_EQ(writer.getErrors().size(), 1U);
}

TEST(ZipWriterTest, closeSucceedsWithEnoughSpace)
{
    EXPECT_FALSE(isBadAfterWritingArchive(10000));
}
