// SPDX-License-Identifier: LGPL-2.1-or-later

#include <QTest>

#include <App/Application.h>
#include <App/Document.h>
#include <App/DocumentObject.h>
#include <Gui/Application.h>
#include <Gui/ExpressionCompleter.h>
#include <src/App/InitApplication.h>

class ExpressionCompleterTest: public QObject
{
    Q_OBJECT

public:
    ExpressionCompleterTest()
    {
        tests::initApplication();
        if (!Gui::Application::Instance) {
            new Gui::Application(/*GUIenabled=*/false);
        }
    }

private Q_SLOTS:
    void init()
    {
        doc = App::GetApplication().newDocument("Search");
        object = doc->addObject("App::FeaturePython", "Housing");
        object->Label.setValue("Front Motor Bracket");
    }

    void cleanup()
    {
        App::GetApplication().closeDocument(doc->getName());
    }

    void matchesObjectNamesAndLabels()
    {
        Gui::ExpressionLineEdit edit(nullptr, /*noProperty=*/true);
        edit.setDocumentObject(object);
        auto completer = edit.getCompleter();
        completer->slotUpdate(QStringLiteral("fMb"), 3);
        QCOMPARE(completer->completionCount(), 0);

        completer->setFuzzyObjectSearch(true);
        completer->slotUpdate(QStringLiteral("fMb"), 3);
        QCOMPARE(completer->currentCompletion(), QStringLiteral("<<Front Motor Bracket>>"));
        completer->slotUpdate(QStringLiteral("hsg"), 3);
        QCOMPARE(completer->currentCompletion(), QStringLiteral("Housing"));
        completer->slotUpdate(QStringLiteral("Label"), 5);
        QCOMPARE(completer->completionCount(), 0);
    }

    void prefersRenamedLabelsForPartialObjectMatches()
    {
        auto sketch = doc->addObject("App::FeaturePython", "Sketch001");
        Gui::ExpressionLineEdit edit(nullptr, /*noProperty=*/true);
        edit.setDocumentObject(object);
        auto completer = edit.getCompleter();
        completer->setFuzzyObjectSearch(true);

        completer->slotUpdate(QStringLiteral("Sketch"), 6);
        QCOMPARE(completer->currentCompletion(), QStringLiteral("Sketch001"));

        sketch->Label.setValue("Sketch_of_A");
        completer->slotUpdate(QStringLiteral("Sketch"), 6);
        QCOMPARE(completer->completionCount(), 1);
        QCOMPARE(completer->currentCompletion(), QStringLiteral("<<Sketch_of_A>>"));

        sketch->Label.setValue("Sketch001 renamed");
        completer->slotUpdate(QStringLiteral("Sketch001"), 9);
        QCOMPARE(completer->currentCompletion(), QStringLiteral("Sketch001"));
    }

    void respectsPrefixMatching()
    {
        Gui::ExpressionLineEdit edit(nullptr, /*noProperty=*/true);
        edit.setDocumentObject(object);
        auto completer = edit.getCompleter();
        completer->setFuzzyObjectSearch(true);
        edit.setExactMatch(true);
        completer->slotUpdate(QStringLiteral("hsg"), 3);
        QCOMPARE(completer->completionCount(), 0);
        completer->slotUpdate(QStringLiteral("Hou"), 3);
        QCOMPARE(completer->currentCompletion(), QStringLiteral("Housing"));
    }

private:
    App::Document* doc = nullptr;
    App::DocumentObject* object = nullptr;
};

QTEST_MAIN(ExpressionCompleterTest)

#include "ExpressionCompleter.moc"
