// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include "Base/Translation.h"
#include "TranslationTestHelpers.h"

TEST(Translation, FallbackReturnsSource)
{
    Base::Translation::setTranslator(nullptr);
    EXPECT_EQ(std::string("Hello"), Base::Translation::translate("Ctx", "Hello"));
}

TEST(Translation, TranslateHandlerOverrides)
{
    Base::Translation::Test::RecordingTranslator translator;
    translator.translateMode = Base::Translation::Test::RecordingTranslator::TranslateMode::Constant;
    translator.constantTranslation = "Bonjour";

    Base::Translation::Test::ScopedTranslator scoped(&translator);
    EXPECT_EQ(std::string("Bonjour"), Base::Translation::translate("Ctx", "Hello"));

    EXPECT_EQ(translator.translateCalls, 1);
    EXPECT_EQ(translator.lastContext, "Ctx");
    EXPECT_EQ(translator.lastSourceText, "Hello");
    EXPECT_EQ(translator.lastDisambiguation, "");
    EXPECT_EQ(translator.lastN, -1);
}

TEST(Translation, FormatUsesTranslation)
{
    Base::Translation::Test::RecordingTranslator translator;
    translator.translateMode = Base::Translation::Test::RecordingTranslator::TranslateMode::Constant;
    translator.constantTranslation = "Valeur: %1";

    Base::Translation::Test::ScopedTranslator scoped(&translator);
    EXPECT_EQ(std::string("Valeur: 42"), Base::Translation::format("Ctx", "Value: %1", 42));
    EXPECT_EQ(translator.lastContext, "Ctx");
    EXPECT_EQ(translator.lastSourceText, "Value: %1");
}

TEST(Translation, FormatFollowsOrderOfTranslation)
{
    Base::Translation::Test::RecordingTranslator translator;
    translator.translateMode = Base::Translation::Test::RecordingTranslator::TranslateMode::Constant;
    translator.constantTranslation = "%2 dans %1";

    Base::Translation::Test::ScopedTranslator scoped(&translator);
    EXPECT_EQ(
        std::string("Pad dans Body"),
        Base::Translation::format("Ctx", "%1 has %2", "Body", "Pad")
    );
}

TEST(Translation, FormatWithoutTranslatorFormatsSource)
{
    Base::Translation::Test::ScopedTranslator scoped(nullptr);

    const std::string name = "Pad";
    EXPECT_EQ(std::string("\"Pad\" failed"), Base::Translation::format("Ctx", "\"%1\" failed", name));
}

TEST(Translation, SubstituteKeepsPlaceholdersWithoutArgument)
{
    EXPECT_EQ(std::string("a %2 %0 100% %"), Base::Translation::substitute("%1 %2 %0 100% %", {"a"}));
}

TEST(Translation, SubstituteDoesNotExpandArguments)
{
    EXPECT_EQ(std::string("%2 b"), Base::Translation::substitute("%1 %2", {"%2", "b"}));
}

TEST(Translation, SubstituteReadsTwoDigits)
{
    const std::vector<std::string> args {"1", "2", "3", "4", "5", "6", "7", "8", "9", "ten"};
    EXPECT_EQ(std::string("ten0 1"), Base::Translation::substitute("%100 %1", args));
}

TEST(Translation, InstallRemoveHandlersDefaultToFalse)
{
    Base::Translation::setTranslator(nullptr);
    EXPECT_FALSE(Base::Translation::installTranslator("some.qm"));
    EXPECT_FALSE(Base::Translation::removeTranslators({}));
}

TEST(Translation, InstallRemoveHandlersCalled)
{
    Base::Translation::Test::RecordingTranslator translator;
    translator.installResult = true;
    translator.removeResult = true;
    Base::Translation::Test::ScopedTranslator scoped(&translator);

    EXPECT_TRUE(Base::Translation::installTranslator("a.qm"));
    EXPECT_EQ(translator.installCalls, 1);
    EXPECT_EQ(translator.lastInstalledFilename, "a.qm");

    const std::vector<std::string> files {"a.qm", "b.qm"};
    EXPECT_TRUE(Base::Translation::removeTranslators(files));
    EXPECT_EQ(translator.removeCalls, 1);
    EXPECT_EQ(translator.lastRemovedFilenames, files);
}
