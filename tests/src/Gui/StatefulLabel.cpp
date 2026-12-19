// SPDX-License-Identifier: LGPL-2.1-or-later

#include <string>

#include <QApplication>
#include <QProxyStyle>
#include <QSet>
#include <QStyleFactory>
#include <QTest>

#include <App/Application.h>
#include <Base/Color.h>

#include <Gui/Widgets.h>
#include <src/App/InitApplication.h>

namespace
{
const std::string preferences = "User parameter:BaseApp/Preferences/Mod/TestStatefulLabel";

class RecordingStyle: public QProxyStyle
{
public:
    RecordingStyle()
        : QProxyStyle(QStringLiteral("Fusion"))
    {}

    using QProxyStyle::polish;

    void polish(QWidget* widget) override
    {
        polished.insert(widget);
        QProxyStyle::polish(widget);
    }

    QSet<QWidget*> polished;
};
}  // namespace

class testStatefulLabel: public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        tests::initApplication();
    }

    void init()
    {
        userColours()->SetUnsigned("Chosen", Base::Color::asPackedRGB<QColor>(Qt::magenta));
        qApp->setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
        qApp->setStyleSheet(QStringLiteral(
            "Gui--StatefulLabel[state=\"empty\"] { color: blue; }"
            "Gui--StatefulLabel[state=\"solver_failed\"] { color: red; font-weight: bold; }"
        ));
    }

    void cleanup()
    {
        qApp->setStyleSheet(QString());
        userColours()->RemoveUnsigned("Chosen");
    }

    void test_StateChangesAppearance()
    {
        Gui::StatefulLabel label;
        registerStates(label);

        for (int i = 0; i < 2; ++i) {
            label.setState(QStringLiteral("empty"));
            QCOMPARE(label.palette().color(QPalette::WindowText), QColor(Qt::blue));
            QVERIFY(!label.font().bold());

            label.setState(QStringLiteral("solver_failed"));
            QCOMPARE(label.palette().color(QPalette::WindowText), QColor(Qt::red));
            QVERIFY(label.font().bold());
        }
    }

    void test_BoldDoesNotStickAfterUserColour()
    {
        Gui::StatefulLabel label;
        registerStates(label);

        label.setState(QStringLiteral("chosen"));
        QCOMPARE(label.palette().color(QPalette::WindowText), QColor(Qt::magenta));

        label.setState(QStringLiteral("solver_failed"));
        QVERIFY(label.font().bold());

        label.setState(QStringLiteral("empty"));
        QCOMPARE(label.palette().color(QPalette::WindowText), QColor(Qt::blue));
        QVERIFY(!label.font().bold());
    }

    void test_UnknownStateUsesDefaultStyle()
    {
        Gui::StatefulLabel label;
        registerStates(label);
        label.setDefaultStyle(QStringLiteral("Gui--StatefulLabel { color: cyan; }"));

        label.setState(QStringLiteral("solver_failed"));
        label.setState(QStringLiteral("unknown"));
        QCOMPARE(label.palette().color(QPalette::WindowText), QColor(Qt::cyan));
        QVERIFY(!label.font().bold());
    }

    void test_FollowsApplicationStyle_data()
    {
        QTest::addColumn<QString>("last");
        QTest::newRow("application style sheet") << QStringLiteral("empty");
        QTest::newRow("user colour") << QStringLiteral("chosen");
    }

    void test_FollowsApplicationStyle()
    {
        QFETCH(QString, last);
        Gui::StatefulLabel label;
        registerStates(label);
        label.setState(QStringLiteral("empty"));
        label.setState(last);

        // The application deletes its former style here
        auto style = new RecordingStyle;
        qApp->setStyle(style);
        QVERIFY(style->polished.contains(&label));

        label.setState(QStringLiteral("empty"));
        qApp->setStyleSheet(QStringLiteral("Gui--StatefulLabel[state=\"empty\"] { color: yellow; }"));
        QCOMPARE(label.palette().color(QPalette::WindowText), QColor(Qt::yellow));
    }

private:
    static ParameterGrp::handle userColours()
    {
        return App::GetApplication().GetParameterGroupByPath(preferences.c_str());
    }

    static void registerStates(Gui::StatefulLabel& label)
    {
        label.setParameterGroup(preferences);
        label.registerState(QStringLiteral("empty"), QColor(Qt::black));
        label.registerState(QStringLiteral("solver_failed"), QColor(Qt::black));
        label.registerState(QStringLiteral("chosen"), QColor(Qt::black), std::string("Chosen"));
    }
};

QTEST_MAIN(testStatefulLabel)

#include "StatefulLabel.moc"
