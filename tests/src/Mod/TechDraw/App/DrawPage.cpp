// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include <src/App/InitApplication.h>
#include <App/Document.h>
#include <Base/Interpreter.h>
#include <Mod/TechDraw/App/DrawPage.h>
#include <Mod/TechDraw/App/DrawViewDetail.h>
#include <Mod/TechDraw/App/DrawViewSection.h>

class TestDrawPage: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
        Base::Interpreter().loadModule("TechDraw");
    }

    void SetUp() override
    {
        _docName = App::GetApplication().getUniqueDocumentName("test");
        _doc = App::GetApplication().newDocument(_docName.c_str(), "testUser");
    }

    void TearDown() override
    {
        App::GetApplication().closeDocument(_docName.c_str());
    }

    App::Document* document() const
    {
        return _doc;
    }

private:
    std::string _docName;
    App::Document* _doc {};
};

TEST_F(TestDrawPage, nextViewIdentifierStartsAtA)
{
    auto* page = document()->addObject<TechDraw::DrawPage>("Page");

    EXPECT_EQ(page->getNextViewIdentifier(false), "A");
    EXPECT_EQ(page->getNextViewIdentifier(), "A");
    EXPECT_EQ(page->getNextViewIdentifier(false), "B");
}

// A page made before the counter existed, or views made by script, hold
// identifiers the counter never saw: they must not be proposed again.
TEST_F(TestDrawPage, nextViewIdentifierSkipsIdentifiersInUse)
{
    auto* page = document()->addObject<TechDraw::DrawPage>("Page");
    auto* section = document()->addObject<TechDraw::DrawViewSection>("Section");
    section->SectionSymbol.setValue("A");
    auto* detail = document()->addObject<TechDraw::DrawViewDetail>("Detail");
    detail->Reference.setValue("B");
    page->Views.setValues(std::vector<App::DocumentObject*> {section, detail});
    ASSERT_EQ(page->NextViewIdentifierIndex.getValue(), 1L);

    EXPECT_EQ(page->getNextViewIdentifier(false), "C");
    EXPECT_EQ(page->NextViewIdentifierIndex.getValue(), 1L);
    EXPECT_EQ(page->getNextViewIdentifier(), "C");
    EXPECT_EQ(page->getNextViewIdentifier(false), "D");
}
