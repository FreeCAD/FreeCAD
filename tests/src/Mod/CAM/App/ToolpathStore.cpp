// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 sliptonic <shopinthewoods@gmail.com>
// SPDX-FileNotice: Part of the FreeCAD project.

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <numbers>
#include <string>
#include <vector>

#include <gtest/gtest.h>
#include <Base/Exception.h>
#include <Mod/CAM/App/Command.h>
#include <Mod/CAM/App/ToolpathStore.h>

// NOLINTBEGIN(cppcoreguidelines-*,readability-*)
namespace
{
using Path::Command;
namespace Store = Path::ToolpathStore;

std::vector<Command> roundTrip(const std::vector<Command>& commands)
{
    std::vector<Command> result;
    Store::decode(Store::encode(commands), result);
    return result;
}

std::vector<Command> mixedCommands()
{
    return {
        Command("(a comment)", {}),
        Command("G90", {}),
        Command("M6", {{"T", 3.0}}, {{"tool_change_format", std::string("T_M6")}}),
        Command("G0", {{"X", 1.25}, {"Y", -2.5}, {"Z", 10.0}}),
        Command(
            "G1",
            {{"F", 16.6667}, {"X", 1.0 / 3.0}, {"Y", 2.0 / 3.0}, {"Z", -0.1234567891}},
            {{"type", std::string("linking")}, {"weight", 0.25}}
        ),
        Command("G2", {{"F", 10.0}, {"I", 2.5}, {"J", 0.0}, {"X", 5.0}, {"Y", 5.0}}),
        Command("G81", {{"F", 2.5}, {"R", 3.0}, {"X", 10.0}, {"Y", 10.0}, {"Z", -12.0}}),
        Command("G1", {{"A", 45.5}, {"B", -10.0}, {"X", -123456.654321}}),
        Command("G80", {}),
    };
}
}  // namespace

TEST(ToolpathStoreTest, emptyList)
{
    const std::string data = Store::encode({});
    EXPECT_TRUE(Store::isBinary(data));
    std::vector<Command> result {Command("G0", {})};
    Store::decode(data, result);
    EXPECT_TRUE(result.empty());
}

TEST(ToolpathStoreTest, textIsNotBinary)
{
    EXPECT_FALSE(Store::isBinary("G0 X1.000000\n"));
    EXPECT_FALSE(Store::isBinary(""));
    EXPECT_FALSE(Store::isBinary("FCT"));
}

TEST(ToolpathStoreTest, namesParametersAndAnnotationsComeBack)
{
    const auto commands = mixedCommands();
    const auto result = roundTrip(commands);
    ASSERT_EQ(result.size(), commands.size());
    for (std::size_t i = 0; i < commands.size(); ++i) {
        EXPECT_EQ(result[i].Name, commands[i].Name) << "command " << i;
        ASSERT_EQ(result[i].Parameters.size(), commands[i].Parameters.size()) << "command " << i;
        for (const auto& [key, value] : commands[i].Parameters) {
            ASSERT_TRUE(result[i].Parameters.contains(key)) << "command " << i << " " << key;
            EXPECT_NEAR(result[i].Parameters.at(key), value, 0.5 * Store::Resolution)
                << "command " << i << " " << key;
        }
        ASSERT_EQ(result[i].Annotations.size(), commands[i].Annotations.size()) << "command " << i;
    }
    EXPECT_EQ(std::get<std::string>(result[2].Annotations.at("tool_change_format")), "T_M6");
    EXPECT_EQ(std::get<std::string>(result[4].Annotations.at("type")), "linking");
    EXPECT_NEAR(std::get<double>(result[4].Annotations.at("weight")), 0.25, 1e-9);
}

TEST(ToolpathStoreTest, sameTextAsBefore)
{
    // The stored form holds the same information as the G-code text with six decimals.
    const auto commands = mixedCommands();
    const auto result = roundTrip(commands);
    ASSERT_EQ(result.size(), commands.size());
    for (std::size_t i = 0; i < commands.size(); ++i) {
        EXPECT_EQ(result[i].toGCode(), commands[i].toGCode());
    }
}

TEST(ToolpathStoreTest, roundingDoesNotAccumulate)
{
    std::vector<Command> commands;
    for (int i = 0; i < 5000; ++i) {
        commands.emplace_back("G1", std::map<std::string, double> {{"X", i * (1.0 / 3.0)}});
    }
    const auto result = roundTrip(commands);
    ASSERT_EQ(result.size(), commands.size());
    for (std::size_t i = 0; i < commands.size(); ++i) {
        EXPECT_NEAR(
            result[i].Parameters.at("X"),
            commands[i].Parameters.at("X"),
            0.5 * Store::Resolution + 1e-12
        );
    }
}

TEST(ToolpathStoreTest, valuesThatCannotBeRoundedStayExact)
{
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const std::vector<Command> commands {
        Command("G1", {{"X", 1e15}, {"Y", inf}, {"Z", 0.1}}),
        Command("G1", {{"X", -3.0000001e13}, {"Y", nan}, {"Z", 0.2}}),
    };
    const auto result = roundTrip(commands);
    ASSERT_EQ(result.size(), 2U);
    EXPECT_EQ(result[0].Parameters.at("X"), 1e15);
    EXPECT_EQ(result[1].Parameters.at("X"), -3.0000001e13);
    EXPECT_EQ(result[0].Parameters.at("Y"), inf);
    EXPECT_TRUE(std::isnan(result[1].Parameters.at("Y")));
    EXPECT_NEAR(result[1].Parameters.at("Z"), 0.2, 1e-9);
}

TEST(ToolpathStoreTest, commentWithSemicolonComesBack)
{
    Command comment;
    comment.Name = "(a comment; with a semicolon)";
    const auto result = roundTrip({comment, Command("G0", {{"X", 1.0}})});
    ASSERT_EQ(result.size(), 2U);
    EXPECT_EQ(result[0].Name, "(a comment; with a semicolon)");
}

TEST(ToolpathStoreTest, toolAxisComesBack)
{
    std::vector<Command> commands {
        Command("G0", {{"X", 0.0}, {"Z", 5.0}}),
        Command("G1", {{"X", 1.0}, {"Z", 0.0}}),
        Command("G1", {{"X", 2.0}, {"Z", 0.0}}),
        Command("G1", {{"X", 3.0}, {"Z", 0.0}}),
    };
    commands[1].ToolAxis = Base::Vector3d(0.0, 0.0, 1.0);
    commands[3].ToolAxis = Base::Vector3d(0.6, 0.0, 0.8);

    const auto result = roundTrip(commands);
    ASSERT_EQ(result.size(), commands.size());
    EXPECT_FALSE(result[0].ToolAxis.has_value());
    EXPECT_FALSE(result[2].ToolAxis.has_value());
    ASSERT_TRUE(result[1].ToolAxis.has_value());
    ASSERT_TRUE(result[3].ToolAxis.has_value());
    EXPECT_NEAR(result[1].ToolAxis->z, 1.0, Store::Resolution);
    EXPECT_NEAR(result[3].ToolAxis->x, 0.6, Store::Resolution);
    EXPECT_NEAR(result[3].ToolAxis->y, 0.0, Store::Resolution);
    EXPECT_NEAR(result[3].ToolAxis->z, 0.8, Store::Resolution);
    // the parameters of a command with a Tool Axis are not affected
    EXPECT_NEAR(result[3].Parameters.at("X"), 3.0, Store::Resolution);
}

TEST(ToolpathStoreTest, valuesComeBackAsTheirDecimalText)
{
    // A value with six decimals reads back as the same double as its text: a different last
    // bit can round the posted G-code to a different last digit.
    std::vector<double> values {0.1, 28.5775, -28.5775, 0.000001, 123456.654321};
    for (int q = -2000000; q <= 2000000; q += 997) {
        std::array<char, 32> text {};
        std::snprintf(text.data(), text.size(), "%.6f", q * 1e-3 + 0.000123);
        values.push_back(std::strtod(text.data(), nullptr));
    }
    std::vector<Command> commands;
    for (double v : values) {
        commands.emplace_back("G1", std::map<std::string, double> {{"X", v}});
    }
    const auto result = roundTrip(commands);
    ASSERT_EQ(result.size(), commands.size());
    for (std::size_t i = 0; i < commands.size(); ++i) {
        EXPECT_EQ(result[i].Parameters.at("X"), values[i]) << "value " << values[i];
    }
}

TEST(ToolpathStoreTest, toolAxisIsAUnitVectorAgain)
{
    // the components are rounded one by one; the axis read back is a unit vector
    const double c = std::numbers::inv_sqrt3;
    std::vector<Command> commands {Command("G1", {{"X", 1.0}})};
    commands[0].ToolAxis = Base::Vector3d(c, c, c);
    const auto result = roundTrip(commands);
    ASSERT_TRUE(result[0].ToolAxis.has_value());
    EXPECT_NEAR(result[0].ToolAxis->Length(), 1.0, 1e-12);
    EXPECT_NEAR(result[0].ToolAxis->x, c, Store::Resolution);
}

TEST(ToolpathStoreTest, noToolAxisAddsOneByte)
{
    const auto commands = mixedCommands();
    auto withAxis = commands;
    withAxis[3].ToolAxis = Base::Vector3d(0.0, 0.0, 1.0);
    EXPECT_LT(Store::encode(commands).size(), Store::encode(withAxis).size());
}

TEST(ToolpathStoreTest, toolpathAnnotationsComeBack)
{
    const Path::AnnotationMap annotations {
        {"strategy", std::string("waterline")},
        {"ratio", 1.0 / 3.0},
    };
    std::vector<Command> commands;
    Path::AnnotationMap result {{"old", std::string("value")}};
    Store::decode(Store::encode(mixedCommands(), annotations), commands, result);
    EXPECT_EQ(commands.size(), mixedCommands().size());
    ASSERT_EQ(result.size(), 2U);
    EXPECT_EQ(std::get<std::string>(result.at("strategy")), "waterline");
    EXPECT_EQ(std::get<double>(result.at("ratio")), 1.0 / 3.0);

    // annotations with no commands
    Store::decode(Store::encode({}, annotations), commands, result);
    EXPECT_TRUE(commands.empty());
    EXPECT_EQ(result.size(), 2U);
}

TEST(ToolpathStoreTest, refusedDataChangesNothing)
{
    std::vector<Command> commands {Command("G0", {{"X", 1.0}})};
    Path::AnnotationMap annotations {{"kept", std::string("yes")}};
    const std::string data = Store::encode(mixedCommands(), {{"new", 1.0}});
    EXPECT_THROW(
        Store::decode(std::string_view(data).substr(0, data.size() - 1), commands, annotations),
        Base::BadFormatError
    );
    EXPECT_EQ(commands.size(), 1U);
    EXPECT_TRUE(annotations.contains("kept"));
}

TEST(ToolpathStoreTest, damagedDataIsRefused)
{
    const std::string data = Store::encode(mixedCommands());
    std::vector<Command> result;

    EXPECT_THROW(Store::decode("G0 X1.000000\n", result), Base::BadFormatError);

    std::string wrongVersion = data;
    wrongVersion[4] = 99;
    EXPECT_THROW(Store::decode(wrongVersion, result), Base::BadFormatError);

    // Each truncated form must be refused; none may crash or return a partial list.
    for (std::size_t length = 0; length < data.size(); ++length) {
        result.clear();
        EXPECT_THROW(Store::decode(std::string_view(data).substr(0, length), result), Base::BadFormatError)
            << "length " << length;
        EXPECT_TRUE(result.empty()) << "length " << length;
    }
}

namespace
{
std::string varint(std::uint64_t v)
{
    std::string out;
    while (v >= 0x80) {
        out += static_cast<char>((v & 0x7F) | 0x80);
        v >>= 7;
    }
    out += static_cast<char>(v);
    return out;
}

// Commands "G0 X0" whose X column holds columnLength values.
std::string commandsWithColumn(std::uint64_t commandCount, std::uint64_t columnLength)
{
    std::string d = "FCTP";
    d += static_cast<char>(Store::FormatVersion);
    d += varint(commandCount);
    d += varint(2) + varint(2) + "G0" + varint(1) + "X";                    // strings
    d += varint(1) + varint(0) + '\0' + varint(1) + varint(1) + varint(0);  // one shape: G0 X
    for (std::uint64_t i = 0; i < commandCount; ++i) {
        d += varint(0);  // shape of each command
    }
    d += varint(1) + varint(1) + varint(columnLength) + '\0';  // X column, quantized
    for (std::uint64_t i = 0; i < columnLength; ++i) {
        d += varint(0);
    }
    d += varint(0);              // no annotation columns
    d += '\0';                   // no tool axis
    d += varint(0) + varint(0);  // no string annotations, no toolpath annotations
    return d;
}
}  // namespace

TEST(ToolpathStoreTest, columnLengthMustAgreeWithTheCommands)
{
    std::vector<Command> result;
    Store::decode(commandsWithColumn(3, 3), result);
    ASSERT_EQ(result.size(), 3U);
    EXPECT_EQ(result[2].Name, "G0");
    EXPECT_TRUE(result[2].Parameters.contains("X"));

    // The column lengths are checked before any command is made, so a damaged command count
    // cannot take memory for commands the data does not hold.
    result.clear();
    EXPECT_THROW(Store::decode(commandsWithColumn(3, 2), result), Base::BadFormatError);
    EXPECT_THROW(Store::decode(commandsWithColumn(3, 4), result), Base::BadFormatError);
    EXPECT_TRUE(result.empty());
}

TEST(ToolpathStoreTest, changedBytesDoNotCrash)
{
    const std::string data = Store::encode(mixedCommands());
    for (std::size_t i = 5; i < data.size(); ++i) {
        for (const char value : {'\0', '\x7f', '\xff'}) {
            std::string changed = data;
            changed[i] = value;
            std::vector<Command> result;
            try {
                Store::decode(changed, result);
            }
            catch (const Base::BadFormatError&) {
            }
        }
    }
    SUCCEED();
}
// NOLINTEND(cppcoreguidelines-*,readability-*)
