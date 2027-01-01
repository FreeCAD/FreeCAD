#include <gtest/gtest.h>

#include <Base/InputSource.h>

#include <sstream>
#include <string>
#include <vector>

TEST(StdInputStream, SanitizesNullAndInvalidUtf8)
{
    // bytes: 'A' 0xC3 0x28 'B' 0x00 'C' 0x80
    // - 0xC3 0x28 is an invalid 2-byte sequence; we replace the lead byte with '?'
    // - 0x00 is replaced with '?'
    // - 0x80 is a stray continuation byte; replaced with '?'
    std::string bytes;
    bytes.push_back('A');
    bytes.push_back(static_cast<char>(0xC3));
    bytes.push_back(static_cast<char>(0x28));
    bytes.push_back('B');
    bytes.push_back(static_cast<char>(0x00));
    bytes.push_back('C');
    bytes.push_back(static_cast<char>(0x80));

    std::istringstream in(std::string(bytes.data(), bytes.size()), std::ios::binary);
    Base::StdInputStream stream(in);

    XMLByte out[32] {};
    const XMLSize_t n = stream.readBytes(out, sizeof(out));
    ASSERT_EQ(n, bytes.size());

    // Ensure no embedded NUL remains.
    for (XMLSize_t i = 0; i < n; ++i) {
        EXPECT_NE(out[i], static_cast<XMLByte>(0)) << "NUL byte remained at index " << i;
    }

    EXPECT_EQ(out[0], static_cast<XMLByte>('A'));
    EXPECT_EQ(out[1], static_cast<XMLByte>('?'));  // invalid lead byte replaced
    EXPECT_EQ(out[2], static_cast<XMLByte>('('));  // ASCII preserved
    EXPECT_EQ(out[3], static_cast<XMLByte>('B'));
    EXPECT_EQ(out[4], static_cast<XMLByte>('?'));  // embedded NUL replaced
    EXPECT_EQ(out[5], static_cast<XMLByte>('C'));
    EXPECT_EQ(out[6], static_cast<XMLByte>('?'));  // stray continuation replaced
}

namespace
{

std::string readInChunks(const std::string& bytes, XMLSize_t chunkSize)
{
    std::istringstream in(bytes, std::ios::binary);
    Base::StdInputStream stream(in);

    std::string result;
    std::vector<XMLByte> out(chunkSize);
    for (std::size_t calls = 0; calls <= bytes.size() + 1; ++calls) {
        const XMLSize_t n = stream.readBytes(out.data(), chunkSize);
        EXPECT_LE(n, chunkSize);
        if (n == 0) {
            break;
        }
        result.append(reinterpret_cast<const char*>(out.data()), n);
    }
    return result;
}

}  // namespace

TEST(StdInputStream, KeepsCharacterSplitBetweenReads)
{
    for (const std::string character : {"\xC3\x9F", "\xE2\x80\x93", "\xF0\x9F\x98\x80"}) {
        for (std::size_t split = 1; split < character.size(); ++split) {
            const std::string bytes = std::string(8 - split, 'x') + character + "end";
            EXPECT_EQ(readInChunks(bytes, 8), bytes) << "split after byte " << split;
        }
    }
}

TEST(StdInputStream, KeepsCharactersForAnyChunkSize)
{
    std::string bytes;
    for (int i = 0; i < 6; ++i) {
        bytes += "Stra\xC3\x9F"
                 "e \xE2\x80\x93 \xF0\x9F\x98\x80\xC3\xA4\xE2\x82\xAC";
    }
    for (XMLSize_t chunkSize = 4; chunkSize <= 17; ++chunkSize) {
        EXPECT_EQ(readInChunks(bytes, chunkSize), bytes) << "chunk size " << chunkSize;
    }
}

TEST(StdInputStream, SanitizesCharacterCutOffAtEnd)
{
    EXPECT_EQ(readInChunks("AB\xC3", 2), "AB?");
    EXPECT_EQ(readInChunks("AB\xC3", 32), "AB?");
    EXPECT_EQ(readInChunks("AB\xF0\x9F\x98", 4), "AB???");
}

TEST(StdInputStream, SanitizesInvalidBytesAcrossReads)
{
    EXPECT_EQ(readInChunks(std::string(8, 'x') + "\x80" + "A", 8), std::string(8, 'x') + "?A");
    EXPECT_EQ(readInChunks("1234567\xC3(", 8), "1234567?(");
    EXPECT_EQ(readInChunks(std::string("1234567\xC3\x9F\0Z", 11), 8), "1234567\xC3\x9F?Z");
}

TEST(StdInputStream, NeverStopsEarlyOnTinyReads)
{
    const std::string bytes = "a\xE2\x80\x93"
                              "b\xF0\x9F\x98\x80"
                              "c";
    for (XMLSize_t chunkSize = 1; chunkSize <= 3; ++chunkSize) {
        const std::string result = readInChunks(bytes, chunkSize);
        EXPECT_EQ(result.size(), bytes.size()) << "chunk size " << chunkSize;
        EXPECT_TRUE(!result.empty() && result.back() == 'c') << "chunk size " << chunkSize;
    }
}
