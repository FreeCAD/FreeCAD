// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <QString>

#include <Base/NumericFormatting.h>
#include <Mod/Spreadsheet/App/Utils.h>

namespace
{
class SpreadsheetFormatNumber: public ::testing::Test
{
protected:
    void SetUp() override
    {
        previous = Base::currentNumericLocaleContext();
    }

    void TearDown() override
    {
        Base::publishNumericLocaleContext(previous);
    }

    static void useLocale(const char* localeId)
    {
        Base::publishNumericLocaleContext(Base::createNumericLocaleContext(localeId));
    }

private:
    Base::NumericLocaleContext previous;
};
}  // namespace

TEST_F(SpreadsheetFormatNumber, omitsDigitGrouping)
{
    useLocale("en_US");
    EXPECT_EQ(Spreadsheet::formatNumber(2980.0, 2), QStringLiteral("2980.00"));
    EXPECT_EQ(Spreadsheet::formatNumber(1234567.5, 2), QStringLiteral("1234567.50"));
    EXPECT_EQ(Spreadsheet::formatNumber(1000.0, 0), QStringLiteral("1000"));
    EXPECT_EQ(Spreadsheet::formatNumber(-2980.26, 1), QStringLiteral("-2980.3"));
}

TEST_F(SpreadsheetFormatNumber, usesLocaleDecimalSeparator)
{
    useLocale("de_DE");
    EXPECT_EQ(Spreadsheet::formatNumber(1234567.5, 2), QStringLiteral("1234567,50"));
    EXPECT_EQ(Spreadsheet::formatNumber(78.0, 1), QStringLiteral("78,0"));
}
