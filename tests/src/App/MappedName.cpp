// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include "App/ComplexGeoData.h"
#include "App/MappedName.h"

#include <Base/BytesView.h>

#include <string>
#include <utility>
#include <vector>

// NOLINTBEGIN(readability-magic-numbers)

static Base::BytesView bv(const char* s)
{
    return s ? Base::asBytes(s) : Base::BytesView {};
}

static Base::BytesView bv(const char* s, std::size_t size)
{
    return Base::asBytes(s, size);
}

TEST(MappedName, defaultConstruction)
{
    // Act
    Data::MappedName mappedName;

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), true);
    EXPECT_EQ(mappedName.size(), 0);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), Base::BytesView {}));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, namedConstruction)
{
    // Act
    Data::MappedName mappedName("TEST");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, namedConstructionWithMaxSize)
{
    // Act
    Data::MappedName mappedName(std::string_view("TEST", 2));

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 2);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TE")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, namedConstructionDiscardPrefix)
{
    // Arrange
    std::string name = std::string(Data::ELEMENT_MAP_PREFIX) + "TEST";

    // Act
    Data::MappedName mappedName(name.c_str());

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, namedConstructionWithMaxSizeDiscardPrefix)
{
    // Arrange
    std::string name = std::string(Data::ELEMENT_MAP_PREFIX) + "TESTTAIL";

    // Act
    Data::MappedName mappedName(std::string_view(name).substr(0, Data::ELEMENT_MAP_PREFIX_SIZE + 4));

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, stringNamedConstruction)
{
    // Act
    Data::MappedName mappedName(std::string("TEST"));

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, stringNamedConstructionDiscardPrefix)
{
    // Arrange
    std::string name = std::string(Data::ELEMENT_MAP_PREFIX) + "TEST";

    // Act
    Data::MappedName mappedName(name);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, constructFromIndexedNameNoIndex)
{
    // Arrange
    Data::IndexedName indexedName {"INDEXED_NAME"};

    // Act
    Data::MappedName mappedName {indexedName};

    // Assert
    EXPECT_EQ(mappedName.dataBytes().data(), Base::asBytes(indexedName.getType()).data());
    EXPECT_EQ(mappedName.isRaw(), true);
}

TEST(MappedName, constructFromIndexedNameWithIndex)
{
    // Arrange
    Data::IndexedName indexedName {"INDEXED_NAME", 1};

    // Act
    Data::MappedName mappedName {indexedName};

    // Assert
    EXPECT_NE(mappedName.dataBytes().data(), Base::asBytes(indexedName.getType()).data());
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.toString(), indexedName.toString());
}

TEST(MappedName, copyConstructor)
{
    // Arrange
    Data::MappedName temp("TEST");

    // Act
    Data::MappedName mappedName(temp);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, copyConstructorWithPostfix)
{
    // Arrange
    Data::MappedName temp("TEST");

    // Act
    Data::MappedName mappedName(temp, "POSTFIXTEST");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 15);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTEST")));

    // Act
    Data::MappedName mappedName2(mappedName, "ANOTHERPOSTFIX");

    // Assert
    EXPECT_EQ(mappedName2.isRaw(), false);
    EXPECT_EQ(mappedName2.empty(), false);
    EXPECT_EQ(mappedName2.size(), 29);
    EXPECT_TRUE(Base::equalBytes(mappedName2.dataBytes(), bv("TESTPOSTFIXTEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName2.postfixBytes(), bv("ANOTHERPOSTFIX")));
}

TEST(MappedName, copyConstructorStartpos)
{
    // Arrange
    Data::MappedName temp(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    Data::MappedName mappedName(temp, 2, -1);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 13);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("ST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTEST")));
}

TEST(MappedName, copyConstructorStartposAndSize)
{
    // Arrange
    Data::MappedName temp(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    Data::MappedName mappedName(temp, 2, 6);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 6);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("ST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POST")));
}

TEST(MappedName, moveConstructor)
{
    // Arrange
    Data::MappedName temp(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    Data::MappedName mappedName(std::move(temp));

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 15);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTEST")));
}

namespace
{
template<typename T>
concept CanBorrow = requires(T&& text) { Data::MappedName::fromRawData(std::forward<T>(text)); };
}  // namespace

// fromRawData() borrows, so a container may only be passed if it is named.
static_assert(CanBorrow<std::string&>);
static_assert(CanBorrow<const std::string&>);
static_assert(!CanBorrow<std::string>);
static_assert(!CanBorrow<const std::string>);
static_assert(CanBorrow<std::string_view>);
static_assert(CanBorrow<const char*>);
static_assert(CanBorrow<const char (&)[4]>);
static_assert(CanBorrow<Base::BytesView>);
static_assert(CanBorrow<std::vector<std::byte>&>);
static_assert(!CanBorrow<std::vector<std::byte>>);

TEST(MappedName, fromRawData)
{
    // Act
    Data::MappedName mappedName = Data::MappedName::fromRawData(std::string_view("TESTTEST", 8));

    // Assert
    EXPECT_EQ(mappedName.isRaw(), true);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 8);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TESTTEST", 8)));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, fromRawDataCopy)
{
    // Arrange
    const std::string testBytes("TESTTEST", 8);
    Data::MappedName temp = Data::MappedName::fromRawData(
        Base::asBytes(testBytes.data(), testBytes.size())
    );
    temp.append("TESTPOSTFIX");
    temp.compact();  // Always call compact before accessing data!

    // Act
    Data::MappedName mappedName = Data::MappedName::fromRawData(temp, 0);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), true);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 19);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TESTTEST", 8)));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("TESTPOSTFIX")));
}

TEST(MappedName, fromRawDataCopyStartposAndSize)
{
    // Arrange
    const std::string testBytes("TESTTEST", 8);
    Data::MappedName temp = Data::MappedName::fromRawData(
        Base::asBytes(testBytes.data(), testBytes.size())
    );
    temp.append("ABCDEFGHIJKLM");  // postfix
    temp.compact();                // Always call compact before accessing data!

    // Act
    Data::MappedName mappedName = Data::MappedName::fromRawData(temp, 2, 13);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), true);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 13);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("STTEST", 6)));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("ABCDEFG")));
}

TEST(MappedName, assignmentOperator)
{
    // Arrange
    Data::MappedName temp(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    Data::MappedName mappedName = temp;

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 15);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTEST")));
}

TEST(MappedName, assignmentOperatorString)
{
    // Arrange
    Data::MappedName mappedName;

    // Act
    mappedName = std::string("TEST");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, assignmentOperatorConstCharPtr)
{
    // Arrange
    Data::MappedName mappedName;

    // Act
    mappedName = "TEST";

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, assignmentOperatorMove)
{
    // Arrange
    Data::MappedName temp(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    Data::MappedName mappedName = std::move(temp);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 15);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTEST")));
}

TEST(MappedName, streamInsertionOperator)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");
    std::stringstream ss;

    // Act
    ss << mappedName;

    // Assert
    EXPECT_EQ(ss.str(), std::string("TESTPOSTFIXTEST"));
}

TEST(MappedName, comparisonOperators)
{
    // Arrange
    Data::MappedName mappedName1(Data::MappedName("TEST"), "POSTFIXTEST");
    Data::MappedName mappedName2(Data::MappedName("TEST"), "POSTFIXTEST");
    Data::MappedName mappedName3(Data::MappedName("TESTPOST"), "FIXTEST");
    Data::MappedName mappedName4(Data::MappedName("THIS"), "ISDIFFERENT");

    // Act & Assert
    EXPECT_EQ(mappedName1 == mappedName1, true);
    EXPECT_EQ(mappedName1 == mappedName2, true);
    EXPECT_EQ(mappedName1 == mappedName3, true);
    EXPECT_EQ(mappedName1 == mappedName4, false);

    EXPECT_EQ(mappedName1 != mappedName1, false);
    EXPECT_EQ(mappedName1 != mappedName2, false);
    EXPECT_EQ(mappedName1 != mappedName3, false);
    EXPECT_EQ(mappedName1 != mappedName4, true);
}

TEST(MappedName, additionOperators)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    mappedName += "POST1";
    mappedName += std::string("POST2");
    mappedName += bv("POST3");
    mappedName += Data::MappedName("POST4");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 35);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTESTPOST1POST2POST3POST4")));

    // Arrange
    mappedName = Data::MappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    mappedName = mappedName + Data::MappedName("POST5");
    mappedName = mappedName + "POST6";
    mappedName = mappedName + std::string("POST7");
    mappedName = mappedName + bv("POST8");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 35);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTESTPOST5POST6POST7POST8")));
}

TEST(MappedName, append)
{
    // Arrange
    Data::MappedName mappedName;

    // Act
    mappedName.append("TEST");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 4);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));

    // Act
    mappedName.append("POSTFIX");

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 11);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIX")));

    // Act
    mappedName.append(std::string_view("ANOTHERPOSTFIX", 5));

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 16);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXANOTH")));
}

TEST(MappedName, appendMappedNameObj)
{
    // Arrange
    Data::MappedName mappedName;
    Data::MappedName temp(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    mappedName.append(temp);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 15);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTEST")));

    // Act
    mappedName.append(temp, 2, 7);

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 22);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), bv("POSTFIXTESTSTPOSTF")));
}

TEST(MappedName, toString)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act & Assert
    EXPECT_EQ(mappedName.toString(0), "TESTPOSTFIXTEST");
    EXPECT_EQ(mappedName.toString(0), std::string("TESTPOSTFIXTEST"));
    EXPECT_EQ(mappedName.toString(2, 8), "STPOSTFI");
    EXPECT_EQ(mappedName.toString(2, 8), std::string("STPOSTFI"));
}

TEST(MappedName, toStringKeepsEmbeddedNul)
{
    // Arrange
    const std::string data("A\0B", 3);
    const std::string postfix("C\0D", 3);
    Data::MappedName mappedName(data);
    mappedName += postfix;

    // Act & Assert
    EXPECT_EQ(mappedName.toString(), data + postfix);
    EXPECT_EQ(mappedName.toString(1, 4), std::string("\0BC\0", 4));
}

TEST(MappedName, constructorWithPostfixCopiesRawData)
{
    // Arrange
    const std::string buffer("ABCDEF");
    const auto borrowed = Data::MappedName::fromRawData(std::string_view(buffer));

    // Act
    const Data::MappedName mappedName(borrowed, "XY");

    // Assert
    EXPECT_FALSE(mappedName.isRaw());
    EXPECT_NE(reinterpret_cast<const char*>(mappedName.dataBytes().data()), buffer.data());
    EXPECT_EQ(mappedName.toString(), "ABCDEFXY");
}

TEST(MappedName, fromRawDataClampsSize)
{
    // Arrange
    const Data::MappedName other(Data::MappedName("ab"), "cd");

    // Act
    const auto res = Data::MappedName::fromRawData(other, 0, 10);
    const auto tail = Data::MappedName::fromRawData(other, 1, 10);

    // Assert
    EXPECT_EQ(res.size(), 4);
    EXPECT_EQ(res.toString(), "abcd");
    EXPECT_EQ(tail.size(), 3);
    EXPECT_EQ(tail.toString(), "bcd");
}

TEST(MappedName, appendPostfixToEmptyIsNotRaw)
{
    // Arrange
    Data::MappedName other = Data::MappedName::fromRawData("abc");
    other += "XYZ";
    ASSERT_TRUE(other.isRaw());
    Data::MappedName mappedName;

    // Act: take the whole (owned) postfix of a raw name
    mappedName.append(other, 3, 3);

    // Assert
    EXPECT_EQ(mappedName.toString(), "XYZ");
    EXPECT_FALSE(mappedName.isRaw());
}

TEST(MappedName, toRawBytes)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act & Assert
    EXPECT_TRUE(Base::equalBytes(mappedName.toRawBytes().view(), bv("TESTPOSTFIXTEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.toRawBytes(3).view(), bv("TPOSTFIXTEST")));
    EXPECT_TRUE(Base::equalBytes(mappedName.toRawBytes(7, 3).view(), bv("TFI")));
    EXPECT_TRUE(Base::equalBytes(mappedName.toRawBytes(502, 5).view(), Base::BytesView {}));
}

TEST(MappedName, toIndexedNameASCIIOnly)
{
    // Arrange
    Data::MappedName mappedName {"MAPPED_NAME"};

    // Act
    auto indexedName = mappedName.toIndexedName();

    // Assert
    EXPECT_FALSE(indexedName.isNull());
}

TEST(MappedName, toIndexedNameInvalid)
{
    // Arrange
    Data::MappedName mappedName {"MAPPED-NAME"};

    // Act
    auto indexedName = mappedName.toIndexedName();

    // Assert
    EXPECT_TRUE(indexedName.isNull());
}

TEST(MappedName, appendToBuffer)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");
    std::string buffer("STUFF");

    // Act
    mappedName.appendToBuffer(buffer);

    // Assert
    EXPECT_EQ(buffer, std::string("STUFFTESTPOSTFIXTEST"));

    // Act
    mappedName.appendToBuffer(buffer, 2, 7);

    // Assert
    EXPECT_EQ(buffer, std::string("STUFFTESTPOSTFIXTESTSTPOSTF"));
}

TEST(MappedName, appendToBufferStartingInPostfix)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");
    std::string buffer;

    // Act
    mappedName.appendToBuffer(buffer, 6, 3);

    // Assert
    EXPECT_EQ(buffer, "STF");
    EXPECT_EQ(mappedName.toString(10, 3), "XTE");
}

TEST(MappedName, appendSelf)
{
    // Arrange
    Data::MappedName mappedName("AB");
    mappedName += "cd";
    Data::MappedName partial(mappedName);

    // Act
    mappedName += mappedName;
    partial.append(partial, 1);

    // Assert
    EXPECT_EQ(mappedName.toString(), "ABcdABcd");
    EXPECT_EQ(partial.toString(), "ABcdBcd");
}

TEST(MappedName, appendToBufferWithPrefix)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");
    std::string buffer("STUFF");
    std::string elemMapPrefix = Data::ELEMENT_MAP_PREFIX;

    // Act
    mappedName.appendToBufferWithPrefix(buffer);

    // Assert
    EXPECT_EQ(buffer, std::string("STUFF") + elemMapPrefix + std::string("TESTPOSTFIXTEST"));

    // Arrange
    Data::MappedName mappedName2("TEST");  // If mappedName does not have a postfix and is a valid
                                           // indexedName: prefix is not added

    // Act
    mappedName2.appendToBufferWithPrefix(buffer);

    // Assert
    EXPECT_EQ(
        buffer,
        std::string("STUFF") + elemMapPrefix + std::string("TESTPOSTFIXTEST")
            + /*missing prefix*/ std::string("TEST")
    );
}

TEST(MappedName, toPrefixedString)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");
    std::string buffer("STUFF");
    std::string elemMapPrefix = Data::ELEMENT_MAP_PREFIX;

    // Act
    buffer += mappedName.toPrefixedString();

    // Assert
    EXPECT_EQ(buffer, std::string("STUFF") + elemMapPrefix + std::string("TESTPOSTFIXTEST"));

    // Arrange
    Data::MappedName mappedName2("TEST");  // If mappedName does not have a postfix and is a valid
                                           // indexedName: prefix is not added

    // Act
    buffer += mappedName2.toPrefixedString();

    // Assert
    EXPECT_EQ(
        buffer,
        std::string("STUFF") + elemMapPrefix + std::string("TESTPOSTFIXTEST")
            + /*missing prefix*/ std::string("TEST")
    );
}

TEST(MappedName, toBytes)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act & Assert
    EXPECT_TRUE(Base::equalBytes(mappedName.toBytes().view(), bv("TESTPOSTFIXTEST")));
}

TEST(MappedName, compare)
{
    // Arrange
    Data::MappedName mappedName1(Data::MappedName("TEST"), "POSTFIXTEST");
    Data::MappedName mappedName2(Data::MappedName("TEST"), "POSTFIXTEST");
    Data::MappedName mappedName3(Data::MappedName("TESTPOST"), "FIXTEST");
    Data::MappedName mappedName4(Data::MappedName("THIS"), "ISDIFFERENT");
    Data::MappedName mappedName5(Data::MappedName("SH"), "ORTHER");
    Data::MappedName mappedName6(Data::MappedName("VERYVERYVERY"), "VERYMUCHLONGER");

    // Act & Assert
    EXPECT_EQ(mappedName1.compare(mappedName1), 0);
    EXPECT_EQ(mappedName1.compare(mappedName2), 0);
    EXPECT_EQ(mappedName1.compare(mappedName3), 0);
    EXPECT_EQ(mappedName1.compare(mappedName4), -1);
    EXPECT_EQ(mappedName1.compare(mappedName5), 1);
    EXPECT_EQ(mappedName1.compare(mappedName6), -1);

    EXPECT_EQ(mappedName1 < mappedName1, false);
    EXPECT_EQ(mappedName1 < mappedName2, false);
    EXPECT_EQ(mappedName1 < mappedName3, false);
    EXPECT_EQ(mappedName1 < mappedName4, true);
    EXPECT_EQ(mappedName1 < mappedName5, false);
    EXPECT_EQ(mappedName1 < mappedName6, true);
}

TEST(MappedName, subscriptOperator)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act & Assert
    EXPECT_EQ(mappedName[0], 'T');
    EXPECT_EQ(mappedName[1], 'E');
    EXPECT_EQ(mappedName[2], 'S');
    EXPECT_EQ(mappedName[3], 'T');
    EXPECT_EQ(mappedName[4], 'P');
    EXPECT_EQ(mappedName[5], 'O');
    EXPECT_EQ(mappedName[6], 'S');
    EXPECT_EQ(mappedName[7], 'T');
    EXPECT_EQ(mappedName[8], 'F');
    EXPECT_EQ(mappedName[9], 'I');
}

TEST(MappedName, copy)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    Data::MappedName mappedName2 = mappedName.copy();

    // Assert
    EXPECT_EQ(mappedName, mappedName2);
}

TEST(MappedName, compact)
{
    // Arrange
    Data::MappedName mappedName = Data::MappedName::fromRawData(std::string_view("TESTTEST", 8));

    // Act
    mappedName.compact();

    // Assert
    EXPECT_EQ(mappedName.isRaw(), false);
    EXPECT_EQ(mappedName.empty(), false);
    EXPECT_EQ(mappedName.size(), 8);
    EXPECT_TRUE(Base::equalBytes(mappedName.dataBytes(), bv("TESTTEST", 8)));
    EXPECT_TRUE(Base::equalBytes(mappedName.postfixBytes(), Base::BytesView {}));
}

TEST(MappedName, boolOperator)
{
    // Arrange
    Data::MappedName mappedName;

    // Act & Assert
    EXPECT_EQ((bool)mappedName, false);

    // Arrange
    mappedName.append("TEST");

    // Act & Assert
    EXPECT_EQ((bool)mappedName, true);
}

TEST(MappedName, clear)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act
    mappedName.clear();

    // Assert
    EXPECT_EQ(mappedName.empty(), true);
}

TEST(MappedName, find)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act & Assert
    EXPECT_EQ(mappedName.find(""), 0);
    EXPECT_EQ(mappedName.find(std::string("")), 0);
    EXPECT_EQ(mappedName.find("TEST"), 0);
    EXPECT_EQ(mappedName.find("STPO"), 2);  // found across data and postfix
    EXPECT_EQ(mappedName.find("POST"), 4);
    EXPECT_EQ(mappedName.find("POST", 4), 4);
    EXPECT_EQ(mappedName.find("POST", 5), -1);

    EXPECT_EQ(mappedName.rfind("ST"), 13);
    EXPECT_EQ(mappedName.rfind("ST", 15), 13);
    EXPECT_EQ(mappedName.rfind("ST", 14), 13);
    EXPECT_EQ(mappedName.rfind("ST", 13), 13);
    EXPECT_EQ(mappedName.rfind("ST", 12), 6);
    EXPECT_EQ(mappedName.rfind("ST", 11), 6);
    EXPECT_EQ(mappedName.rfind("ST", 10), 6);
    EXPECT_EQ(mappedName.rfind("ST", 9), 6);
    EXPECT_EQ(mappedName.rfind("ST", 8), 6);
    EXPECT_EQ(mappedName.rfind("ST", 7), 6);
    EXPECT_EQ(mappedName.rfind("ST", 6), 6);
    EXPECT_EQ(mappedName.rfind("ST", 5), 2);
    EXPECT_EQ(mappedName.rfind("ST", 4), 2);
    EXPECT_EQ(mappedName.rfind("ST", 3), 2);
    EXPECT_EQ(mappedName.rfind("ST", 2), 2);
    EXPECT_EQ(mappedName.rfind("ST", 1), -1);
    EXPECT_EQ(mappedName.rfind("ST", 0), -1);
}

TEST(MappedName, findPreservesEmbeddedNullBytes)
{
    // Arrange
    const std::string name {"AA\0BB", 5};
    const std::string needle {"A\0B", 3};
    const Data::MappedName mappedName(name);

    // Act & Assert
    EXPECT_EQ(mappedName.find(std::string_view(needle)), 1);
    EXPECT_EQ(mappedName.find(needle), 1);
    EXPECT_EQ(mappedName.find(needle, 2), -1);
}

TEST(MappedName, rfind)
{
    // Arrange
    Data::MappedName mappedName(Data::MappedName("TEST"), "POSTFIXTEST");

    // Act & Assert
    EXPECT_EQ(mappedName.rfind(""), mappedName.size());
    EXPECT_EQ(mappedName.rfind(std::string("")), mappedName.size());
    EXPECT_EQ(mappedName.rfind("TEST"), 11);
    EXPECT_EQ(mappedName.rfind("STPO"), 2);  // found across data and postfix
    EXPECT_EQ(mappedName.rfind("POST"), 4);
    EXPECT_EQ(mappedName.rfind("POST", 4), 4);
    EXPECT_EQ(mappedName.rfind("POST", 3), -1);

    EXPECT_EQ(mappedName.rfind("ST"), 13);
    EXPECT_EQ(mappedName.rfind("ST", 0), -1);
    EXPECT_EQ(mappedName.rfind("ST", 1), -1);
    EXPECT_EQ(mappedName.rfind("ST", 2), 2);
    EXPECT_EQ(mappedName.rfind("ST", 3), 2);
    EXPECT_EQ(mappedName.rfind("ST", 4), 2);
    EXPECT_EQ(mappedName.rfind("ST", 5), 2);
    EXPECT_EQ(mappedName.rfind("ST", 6), 6);
    EXPECT_EQ(mappedName.rfind("ST", 7), 6);
    EXPECT_EQ(mappedName.rfind("ST", 8), 6);
    EXPECT_EQ(mappedName.rfind("ST", 9), 6);
    EXPECT_EQ(mappedName.rfind("ST", 10), 6);
    EXPECT_EQ(mappedName.rfind("ST", 11), 6);
    EXPECT_EQ(mappedName.rfind("ST", 12), 6);
    EXPECT_EQ(mappedName.rfind("ST", 13), 13);
    EXPECT_EQ(mappedName.rfind("ST", 14), 13);
    EXPECT_EQ(mappedName.rfind("ST", 15), 13);
}

TEST(MappedName, rfindPreservesEmbeddedNullBytes)
{
    // Arrange
    const std::string name {"AB\0CDB", 6};
    const std::string needle {"B\0C", 3};
    const Data::MappedName mappedName(name);

    // Act & Assert
    EXPECT_EQ(mappedName.rfind(std::string_view(needle)), 1);
    EXPECT_EQ(mappedName.rfind(needle), 1);
    EXPECT_EQ(mappedName.rfind(needle, 0), -1);
}

TEST(MappedName, endswith)
{
    // Arrange
    Data::MappedName mappedName("TEST");

    // Act & Assert
    EXPECT_EQ(mappedName.endsWith("TEST"), true);
    EXPECT_EQ(mappedName.endsWith(std::string("TEST")), true);
    EXPECT_EQ(mappedName.endsWith("WASD"), false);

    // Arrange
    mappedName.append("POSTFIX");

    // Act & Assert
    EXPECT_EQ(mappedName.endsWith("TEST"), false);
    EXPECT_EQ(mappedName.endsWith("FIX"), true);
    EXPECT_EQ(mappedName.endsWith("STPOSTFIX"), true);  // across data and postfix
    EXPECT_EQ(mappedName.endsWith("XTPOSTFIX"), false);
}

TEST(MappedName, endsWithPreservesEmbeddedNullBytes)
{
    // Arrange
    const std::string suffix {"A\0BB", 4};
    Data::MappedName mappedName("TEST");
    mappedName.append(suffix);

    // Act & Assert
    EXPECT_EQ(mappedName.endsWith(std::string_view(suffix)), true);
    EXPECT_EQ(mappedName.endsWith(suffix), true);
}

TEST(MappedName, startsWith)
{
    // Arrange
    Data::MappedName mappedName;

    // Act & Assert
    EXPECT_EQ(mappedName.startsWith(std::string_view()), true);
    EXPECT_EQ(mappedName.startsWith(""), true);
    EXPECT_EQ(mappedName.startsWith(std::string("")), true);
    EXPECT_EQ(mappedName.startsWith("WASD"), false);

    // Arrange
    mappedName.append("TEST");

    // Act & Assert
    EXPECT_EQ(mappedName.startsWith(std::string_view()), true);
    EXPECT_EQ(mappedName.startsWith("TEST"), true);
    EXPECT_EQ(mappedName.startsWith(std::string("TEST")), true);
    EXPECT_EQ(mappedName.startsWith("WASD"), false);
    EXPECT_EQ(mappedName.startsWith("", mappedName.size() + 1), false);
}

TEST(MappedName, searchMatchesJoinedText)
{
    // Searching must not depend on where the name is split into data and postfix:
    // compare with the joined text for every name of up to 6 bytes over {a, b}.
    const std::vector<std::string> texts {"a", "b", "ab", "ba", "aa", "bb", "aab", "abb", "bab"};
    for (int length = 0; length <= 6; ++length) {
        for (int bits = 0; bits < (1 << length); ++bits) {
            std::string whole;
            for (int i = 0; i < length; ++i) {
                whole += (bits & (1 << i)) != 0 ? 'b' : 'a';
            }
            for (int split = 1; split <= length; ++split) {
                const Data::MappedName mappedName(
                    Data::MappedName(whole.substr(0, split)),
                    whole.substr(split)
                );
                for (const auto& text : texts) {
                    const auto expected = [](std::size_t pos) {
                        return pos == std::string::npos ? -1 : static_cast<int>(pos);
                    };
                    const auto info = whole.substr(0, split) + '|' + whole.substr(split) + " " + text;
                    EXPECT_EQ(mappedName.find(text), expected(whole.find(text))) << info;
                    EXPECT_EQ(mappedName.rfind(text), expected(whole.rfind(text))) << info;
                    EXPECT_EQ(mappedName.endsWith(text), whole.ends_with(text)) << info;
                    EXPECT_EQ(mappedName.startsWith(text), whole.starts_with(text)) << info;
                    for (int start = 0; start < length; ++start) {
                        EXPECT_EQ(mappedName.find(text, start), expected(whole.find(text, start)))
                            << info << " from " << start;
                        EXPECT_EQ(mappedName.rfind(text, start), expected(whole.rfind(text, start)))
                            << info << " from " << start;
                        EXPECT_EQ(
                            mappedName.startsWith(text, start),
                            std::string_view(whole).substr(start).starts_with(text)
                        ) << info
                          << " at " << start;
                    }
                }
            }
        }
    }
}

TEST(MappedName, findTagInElementNameHexPositiveIndexNonrecursive)
{
    // The non-recursive version will find just the last tag, prefixed by the POSTFIX_TAG (";:H").
    // It consists of a tag (stored in hexadecimal) and a length (also stored in hex), separated by
    // a colon. In this example, we expect the get ;:H1b:10,F as our element, which is a tag of
    // 0x1b and an indicated length of 0x10 (16 bytes). So the output length is the position of the
    // tag (36) minus the indicated length, giving 20.

    // Arrange
    Data::MappedName mappedName("#94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F");
    long tagOutput {0};
    int lenOutput {0};
    std::string postfix;
    char type {0};

    // Act
    int result = mappedName.findTagInElementName(&tagOutput, &lenOutput, &postfix, &type, false, false);

    // Assert
    EXPECT_EQ(result, 36);       // The location of the tag
    EXPECT_EQ(tagOutput, 0x1b);  // The tag
    EXPECT_EQ(lenOutput, 20);    // The calculated length based on the tag's length parameter
    EXPECT_EQ(postfix, ";:H1b:10,F");
    EXPECT_EQ(type, 'F');  // F=Face
}

TEST(MappedName, findTagInElementNameDecPositiveIndexNonrecursive)
{
    // Test backwards compatibility with the older style decimal tag storage.

    // Arrange
    Data::MappedName mappedName("#94;:G0;XTR;:T19:8,F;:T26,F;BND:-1:0;:T27:16,F");
    long tagOutput {0};
    int lenOutput {0};
    std::string postfix;
    char type {0};

    // Act
    int result = mappedName.findTagInElementName(&tagOutput, &lenOutput, &postfix, &type, false, false);

    // Assert
    EXPECT_EQ(result, 36);     // The location of the tag
    EXPECT_EQ(tagOutput, 27);  // The tag
    EXPECT_EQ(lenOutput, 16);  // The specified length
    EXPECT_EQ(postfix, ";:T27:16,F");
    EXPECT_EQ(type, 'F');  // F=Face
}

TEST(MappedName, findTagInElementNameHexNegativeIndexNonrecursive)
{
    // Test handling a negative index that is flipped to positive

    // Arrange
    Data::MappedName mappedName("#94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H-1b:10,F");
    long tagOutput {0};
    int lenOutput {0};
    std::string postfix;
    char type {0};

    // Act
    int result = mappedName.findTagInElementName(&tagOutput, &lenOutput, &postfix, &type, false, false);

    // Assert
    EXPECT_EQ(result, 36);       // The location of the tag
    EXPECT_EQ(tagOutput, 0x1b);  // The tag is returned positive, even though it was input negative
    EXPECT_EQ(lenOutput, 20);    // The calculated length based on the tag's length parameter
    EXPECT_EQ(postfix, ";:H-1b:10,F");
    EXPECT_EQ(type, 'F');  // F=Face
}

TEST(MappedName, findTagInElementNameHexExpectedNegativeIndexNonrecursive)
{
    // Test handling an untransformed negative index

    // Arrange
    Data::MappedName mappedName("#94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H-1b:10,F");
    long tagOutput {0};
    int lenOutput {0};
    std::string postfix;
    char type {0};

    // Act
    int result = mappedName.findTagInElementName(&tagOutput, &lenOutput, &postfix, &type, true, false);

    // Assert
    EXPECT_EQ(result, 36);        // The location of the tag
    EXPECT_EQ(tagOutput, -0x1b);  // The tag is returned negative
    EXPECT_EQ(lenOutput, 20);     // The calculated length based on the tag's length parameter
    EXPECT_EQ(postfix, ";:H-1b:10,F");
    EXPECT_EQ(type, 'F');  // F=Face
}

TEST(MappedName, findTagInElementNameWithoutTagValue)
{
    // A trailing tag postfix, optionally followed by just a sign, carries no tag to parse.
    for (const char* name : {"Edge1;:H", "Edge1;:H-", "Edge1;:T", "Edge1;:T-"}) {
        Data::MappedName mappedName(name);
        long tagOutput {0};
        int lenOutput {0};

        EXPECT_EQ(mappedName.findTagInElementName(&tagOutput, &lenOutput), -1) << name;
    }
}

TEST(MappedName, findTagInElementNameTagInPostfix)
{
    // The tag postfix ";:H" ends exactly where data ends, or the tag value straddles
    // data and postfix. Either way it must be found as in the unsplit name.
    const Data::MappedName whole("#1;:H1a,F");
    for (const auto& [data, postfix] : {std::pair {"#1;:H", "1a,F"}, std::pair {"#1;:H1", "a,F"}}) {
        const Data::MappedName mappedName(Data::MappedName(data), postfix);
        long tagOutput {0};
        int lenOutput {0};
        long wholeTag {0};
        int wholeLen {0};

        EXPECT_EQ(
            mappedName.findTagInElementName(&tagOutput, &lenOutput),
            whole.findTagInElementName(&wholeTag, &wholeLen)
        ) << data
          << '|' << postfix;
        EXPECT_EQ(tagOutput, 0x1a) << data << '|' << postfix;
        EXPECT_EQ(lenOutput, wholeLen) << data << '|' << postfix;
    }
}

TEST(MappedName, findTagInElementNameTagNotLastAcrossPostfix)
{
    // A tag postfix must end the name. Text following it in postfix makes the
    // tag not the last one, exactly as in the unsplit name.
    const Data::MappedName whole("Edge1;:H1a,F;:M");
    const Data::MappedName mappedName(Data::MappedName("Edge1;:H1a,F"), ";:M");
    long tagOutput {0};
    int lenOutput {0};

    EXPECT_EQ(whole.findTagInElementName(&tagOutput, &lenOutput), -1);
    EXPECT_EQ(mappedName.findTagInElementName(&tagOutput, &lenOutput), -1);
}

TEST(MappedName, findTagInElementNameRecursive)
{
    // Test the recursive resolution of the name

    // Arrange
    Data::MappedName mappedName("#94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F");
    long tagOutput {0};
    int lenOutput {0};
    std::string postfix;
    char type {0};

    // Act
    int result = mappedName.findTagInElementName(&tagOutput, &lenOutput, &postfix, &type, false, true);

    // Assert
    EXPECT_EQ(result, 36);       // The location of the tag
    EXPECT_EQ(tagOutput, 0x1b);  // The tag
    EXPECT_EQ(lenOutput, 27);    // Now includes the next tag, from the recursive search
    EXPECT_EQ(postfix, ";:H1b:10,F");
    EXPECT_EQ(type, 'F');  // F=Face
}

// NOLINTEND(readability-magic-numbers)
