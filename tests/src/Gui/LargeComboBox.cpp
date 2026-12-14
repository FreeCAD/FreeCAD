// SPDX-License-Identifier: LGPL-2.1-or-later

#include <QLineEdit>
#include <QSignalSpy>
#include <QTableView>
#include <QTest>

#include <Gui/LargeComboBox.h>

class TestLargeComboBox: public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void search_data()
    {
        QTest::addColumn<bool>("grid");
        QTest::newRow("list") << false;
        QTest::newRow("grid") << true;
    }

    void search()
    {
        QFETCH(bool, grid);
        Gui::LargeComboBox box;
        box.setGrid(grid);
        box.addItems({QStringLiteral("Alpha"), QStringLiteral("Beta"), QStringLiteral("Al")});
        QSignalSpy activated(&box, qOverload<int>(&QComboBox::activated));
        box.show();
        box.showPopup();
        auto* search = box.findChild<QLineEdit*>();
        QVERIFY(search);
        search->setText(QStringLiteral("Al"));
        QTest::keyClick(search, Qt::Key_Return);
        QVERIFY(!box.isPopupShown());
        QCOMPARE(activated.size(), 1);
        QCOMPARE(activated.first().first().toInt(), 2);
        QCOMPARE(box.currentIndex(), 2);

        box.showPopup();
        QVERIFY(search->text().isEmpty());
        search->setText(QStringLiteral("missing"));
        QTest::keyClick(search, Qt::Key_Return);
        QVERIFY(box.isPopupShown());
        QTest::keyClick(search, Qt::Key_Escape);
        QVERIFY(!box.isPopupShown());
        QCOMPARE(activated.size(), 1);
    }

    void gridSelection()
    {
        Gui::LargeComboBox box;
        box.setGrid(true);
        box.setSearchable(false);
        QVERIFY(box.setProperty("gridRowCount", 2));
        QCOMPARE(box.gridRowCount(), 2);
        QCOMPARE(box.gridFixedColumns(), -1);
        box.addItems({QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")});
        box.setCurrentIndex(2);
        box.show();
        box.showPopup();
        auto* grid = box.findChild<QTableView*>();
        QVERIFY(grid);
        QCOMPARE(grid->currentIndex(), grid->model()->index(0, 1));
        QVERIFY(!grid->model()->index(1, 1).flags());
        const auto cell = grid->model()->index(1, 0);
        QTest::mouseClick(
            grid->viewport(),
            Qt::LeftButton,
            Qt::NoModifier,
            grid->visualRect(cell).center()
        );
        QCOMPARE(box.currentIndex(), 1);
        QVERIFY(!box.isPopupShown());
    }
};

QTEST_MAIN(TestLargeComboBox)

#include "LargeComboBox.moc"
