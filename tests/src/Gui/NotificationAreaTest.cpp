// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileNotice: Part of the FreeCAD project.

#include <array>
#include <memory>
#include <string>

#include <QMenu>
#include <QPointer>
#include <QTest>
#include <QTreeWidget>

#include <App/Application.h>
#include <Base/Console.h>
#include <Base/Parameter.h>
#include <Gui/Application.h>
#include <Gui/NotificationArea.h>
#include <src/App/InitApplication.h>

class NotificationAreaTest: public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        tests::initApplication();
        if (!Gui::Application::Instance) {
            new Gui::Application(false);
        }
        preferences = App::GetApplication().GetParameterGroupByPath(
            "User parameter:BaseApp/Preferences/NotificationArea"
        );
        for (auto& saved : savedPreferences) {
            preferences->GetAttribute(saved.type, saved.name, saved.value, "");
        }
    }

    void cleanupTestCase()
    {
        for (const auto& saved : savedPreferences) {
            if (saved.value.empty()) {
                preferences->RemoveAttribute(saved.type, saved.name);
            }
            else {
                preferences->SetAttribute(saved.type, saved.name, saved.value.c_str());
            }
        }
    }

    void clearItemsBeforeExpiration()
    {
        preferences->SetBool("NotificationAreaEnabled", true);
        preferences->SetBool("NonIntrusiveNotificationsEnabled", true);
        preferences->SetInt("NotificationTime", 1);

        QWidget parent;
        Gui::NotificationArea area(&parent);
        area.pushNotification(
            QStringLiteral("Test"),
            QStringLiteral("notification"),
            Base::LogStyle::Notification
        );

        constexpr int inhibitTimeout = 5000;
        QTRY_COMPARE_WITH_TIMEOUT(area.text(), QStringLiteral("1"), inhibitTimeout);

        // Synchronise the cached items into the tree, as opening the menu would do.
        QVERIFY(QMetaObject::invokeMethod(area.menu(), "aboutToShow", Qt::DirectConnection));
        auto* tree = area.menu()->findChild<QTreeWidget*>();
        QVERIFY(tree);
        QCOMPARE(tree->topLevelItemCount(), 1);
        tree->clear();
        QCOMPARE(tree->topLevelItemCount(), 0);

        // The area is still alive, but the item captured by the callback is gone.
        constexpr int expirationWait = 1200;
        QTest::qWait(expirationWait);
        QCOMPARE(tree->topLevelItemCount(), 0);
    }

    void disableNotifAreaBeforeExpiration()
    {
        preferences->SetBool("NotificationAreaEnabled", true);
        preferences->SetBool("NonIntrusiveNotificationsEnabled", true);
        preferences->SetInt("NotificationTime", 1);

        auto area = std::make_unique<Gui::NotificationArea>();
        QPointer<Gui::NotificationArea> guard(area.get());
        area->pushNotification(
            QStringLiteral("Test"),
            QStringLiteral("notification"),
            Base::LogStyle::Notification
        );

        // Wait for the inhibit timer
        constexpr int inhibitTimeout = 5000;
        QTRY_COMPARE_WITH_TIMEOUT(area->text(), QStringLiteral("1"), inhibitTimeout);

        area.release();
        preferences->SetBool("NotificationAreaEnabled", false);
        constexpr int deletionTimeout = 1000;

        // Check that the notification area has been deleted,
        QTRY_VERIFY_WITH_TIMEOUT(guard.isNull(), deletionTimeout);

        // Check that we don't crashing after existing notifications expired
        constexpr int expirationWait = 1200;
        QTest::qWait(expirationWait);
    }

private:
    struct SavedPreference
    {
        ParameterGrp::ParamType type;
        const char* name;
        std::string value;
    };

    ParameterGrp::handle preferences;
    std::array<SavedPreference, 3> savedPreferences {{
        {ParameterGrp::ParamType::FCBool, "NotificationAreaEnabled", {}},
        {ParameterGrp::ParamType::FCBool, "NonIntrusiveNotificationsEnabled", {}},
        {ParameterGrp::ParamType::FCInt, "NotificationTime", {}},
    }};
};

QTEST_MAIN(NotificationAreaTest)
#include "NotificationAreaTest.moc"
