// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <filesystem>
#include <string>

#include <App/Application.h>
#include <App/Document.h>
#include <App/DocumentObject.h>
#include <App/PropertyLinks.h>
#include <Base/FileInfo.h>
#include <Base/Uuid.h>
#include <src/App/InitApplication.h>

namespace fs = std::filesystem;

/// Links between two documents saved in the same directory
class PropertyXLinkTest: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
    }

    void SetUp() override
    {
        _workingDir = fs::current_path();
        _dir = fs::canonical(fs::temp_directory_path())
            / ("property_links_test-" + Base::Uuid::createUuid());
        fs::create_directories(_dir / "sub");
        _part = newDocument();
        _assembly = newDocument();
    }

    void TearDown() override
    {
        App::GetApplication().closeAllDocuments();
        fs::current_path(_workingDir);
        fs::remove_all(_dir);
    }

    static App::Document* newDocument()
    {
        auto& app = App::GetApplication();
        return app.newDocument(app.getUniqueDocumentName("test").c_str(), "testUser");
    }

    static void save(App::Document* document, const fs::path& path)
    {
        ASSERT_TRUE(document->saveAs(Base::FileInfo::pathToString(path).c_str()));
    }

    App::PropertyXLink* addLink()
    {
        auto* target = _part->addObject("App::FeatureTest", "Target");
        auto* holder = _assembly->addObject("App::FeatureTest", "Holder");
        auto* link = freecad_cast<App::PropertyXLink*>(
            holder->addDynamicProperty("App::PropertyXLink", "XLink")
        );
        EXPECT_TRUE(_part->save());  // so that the target is there after reopening
        link->setValue(target);
        return link;
    }

    /// Opens the assembly without any other document and returns the file its link leads to
    static fs::path linkedFile(const fs::path& assembly)
    {
        auto& app = App::GetApplication();
        app.closeAllDocuments();
        auto* document = app.openDocument(Base::FileInfo::pathToString(assembly).c_str());
        auto* holder = document ? document->getObject("Holder") : nullptr;
        auto* link = holder ? freecad_cast<App::PropertyXLink*>(holder->getPropertyByName("XLink"))
                            : nullptr;
        auto* target = link ? link->getValue() : nullptr;
        return target ? fs::path(target->getDocument()->getFileName()) : fs::path();
    }

    fs::path _workingDir;
    fs::path _dir;
    App::Document* _part {};
    App::Document* _assembly {};
};

TEST_F(PropertyXLinkTest, linkToDocumentOpenedByRelativeName)
{
    fs::current_path(_dir);
    save(_part, "part.FCStd");
    save(_assembly, fs::path("sub") / "asm.FCStd");
    addLink();
    ASSERT_TRUE(_assembly->save());

    EXPECT_EQ(linkedFile(_dir / "sub" / "asm.FCStd"), _dir / "part.FCStd");
}

TEST_F(PropertyXLinkTest, linkFollowsDocumentSavedUnderRelativeName)
{
    fs::current_path(_dir);
    save(_part, _dir / "part.FCStd");
    save(_assembly, _dir / "sub" / "asm.FCStd");
    addLink();
    save(_part, "part2.FCStd");
    ASSERT_TRUE(_assembly->save());

    EXPECT_EQ(linkedFile(_dir / "sub" / "asm.FCStd"), _dir / "part2.FCStd");
}

TEST_F(PropertyXLinkTest, documentPathFollowsRenamedDocument)
{
    save(_part, _dir / "part.FCStd");
    save(_assembly, _dir / "asm.FCStd");
    auto* link = addLink();
    save(_part, _dir / "sub" / "part2.FCStd");

    EXPECT_EQ(fs::path(link->getDocumentPath()), _dir / "sub" / "part2.FCStd");
}

TEST_F(PropertyXLinkTest, linkSurvivesSaveAsToOtherDirectory)
{
    save(_part, _dir / "part.FCStd");
    save(_assembly, _dir / "asm.FCStd");
    addLink();
    save(_assembly, _dir / "sub" / "asm.FCStd");

    EXPECT_EQ(linkedFile(_dir / "sub" / "asm.FCStd"), _dir / "part.FCStd");
}

TEST_F(PropertyXLinkTest, linkSurvivesSaveCopyToOtherDirectory)
{
    save(_part, _dir / "part.FCStd");
    save(_assembly, _dir / "asm.FCStd");
    addLink();
    ASSERT_TRUE(_assembly->save());
    const fs::path copy = _dir / "sub" / "copy.FCStd";
    ASSERT_TRUE(_assembly->saveCopy(Base::FileInfo::pathToString(copy).c_str()));

    EXPECT_EQ(linkedFile(copy), _dir / "part.FCStd");
    EXPECT_EQ(linkedFile(_dir / "asm.FCStd"), _dir / "part.FCStd");
}

// The file must not contain absolute paths
TEST_F(PropertyXLinkTest, linkSurvivesMovedDirectory)
{
    fs::create_directory(_dir / "old");
    save(_part, _dir / "old" / "part.FCStd");
    save(_assembly, _dir / "old" / "asm.FCStd");
    addLink();
    ASSERT_TRUE(_assembly->save());
    App::GetApplication().closeAllDocuments();
    fs::rename(_dir / "old", _dir / "new");

    EXPECT_EQ(linkedFile(_dir / "new" / "asm.FCStd"), _dir / "new" / "part.FCStd");
}
