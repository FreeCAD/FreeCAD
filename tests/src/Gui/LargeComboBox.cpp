// SPDX-License-Identifier: LGPL-2.1-or-later

#include <QFrame>
#include <QLineEdit>
#include <QListView>
#include <QScreen>
#include <QScrollBar>
#include <QStandardItemModel>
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

    void keyboardNavigation_data()
    {
        search_data();
    }

    void keyboardNavigation()
    {
        QFETCH(bool, grid);
        Gui::LargeComboBox box;
        box.setGrid(grid);
        box.setGridFixedColumns(1);
        box.setPopupMaximumHeight(180);
        for (int i = 0; i < 60; ++i) {
            box.addItem(QStringLiteral("Match %1").arg(i, 2, 10, QLatin1Char('0')));
        }
        QSignalSpy activated(&box, qOverload<int>(&QComboBox::activated));
        box.show();
        box.showPopup();
        auto* search = box.findChild<QLineEdit*>();
        auto* view = grid ? static_cast<QAbstractItemView*>(box.findChild<QTableView*>())
                          : box.findChild<QListView*>();
        QVERIFY(search);
        QVERIFY(view);
        search->setText(QStringLiteral("Match"));
        QTest::keyClick(search, Qt::Key_Down);
        QTest::keyClick(search, Qt::Key_Down);
        QCOMPARE(view->currentIndex().row(), 2);
        QTest::keyClick(search, Qt::Key_Up);
        QCOMPARE(view->currentIndex().row(), 1);
        QTest::keyClick(search, Qt::Key_PageDown);
        const int pageRow = view->currentIndex().row();
        QVERIFY(pageRow > 1);
        QTest::keyClick(search, Qt::Key_PageUp);
        QVERIFY(view->currentIndex().row() < pageRow);
        const int selected = view->currentIndex().row();
        QTest::keyClick(search, Qt::Key_Return);
        QCOMPARE(box.currentIndex(), selected);
        QCOMPARE(activated.size(), 1);
        QVERIFY(!box.isPopupShown());

        box.showPopup();
        search->setText(QStringLiteral("missing"));
        QTest::keyClick(search, Qt::Key_Down);
        QTest::keyClick(search, Qt::Key_Up);
        QTest::keyClick(search, Qt::Key_Return);
        QVERIFY(box.isPopupShown());
        QCOMPARE(activated.size(), 1);
        QTest::keyClick(search, Qt::Key_Escape);
    }

    void disabledItems_data()
    {
        search_data();
    }

    void disabledItems()
    {
        QFETCH(bool, grid);
        Gui::LargeComboBox box;
        box.setGrid(grid);
        box.addItem(QStringLiteral("First"));
        box.insertSeparator(1);
        box.addItem(QStringLiteral("Disabled"));
        box.addItem(QStringLiteral("Last"));
        auto* model = qobject_cast<QStandardItemModel*>(box.model());
        QVERIFY(model);
        model->item(2)->setEnabled(false);
        QSignalSpy activated(&box, qOverload<int>(&QComboBox::activated));
        box.show();
        box.showPopup();
        auto* search = box.findChild<QLineEdit*>();
        auto* view = grid ? static_cast<QAbstractItemView*>(box.findChild<QTableView*>())
                          : box.findChild<QListView*>();
        for (int row : {1, 2}) {
            const auto index = view->model()->index(row, 0);
            view->selectionModel()->setCurrentIndex(index, QItemSelectionModel::ClearAndSelect);
            QCOMPARE(view->currentIndex(), index);
            QTest::keyClick(search, Qt::Key_Return);
            QVERIFY(box.isPopupShown());
            QCOMPARE(box.currentIndex(), 0);
            QCOMPARE(activated.size(), 0);
        }
        view->setCurrentIndex(view->model()->index(0, 0));
        QTest::keyClick(search, Qt::Key_Down);
        QCOMPARE(view->currentIndex().row(), 3);
        QTest::keyClick(search, Qt::Key_Return);
        QCOMPARE(box.currentIndex(), 3);
        QCOMPARE(activated.size(), 1);
    }

    void popupGeometry_data()
    {
        search_data();
    }

    void popupGeometry()
    {
        QFETCH(bool, grid);
        Gui::LargeComboBox box;
        box.setGrid(grid);
        box.setSearchable(false);
        box.setGridFixedColumns(grid ? 3 : 1);
        box.resize(350, box.sizeHint().height());
        box.addItem(QStringLiteral("Short"));
        box.show();
        box.showPopup();
        auto* popup = box.findChild<QFrame*>(QStringLiteral("FreeCADLargeComboBoxPopup"));
        QVERIFY(popup);
        const QRect screen = box.screen()->availableGeometry();
        QCOMPARE(popup->width(), qMin(box.width(), screen.width()));
        box.hidePopup();

        box.setItemText(0, QString(40, QLatin1Char('W')));
        box.showPopup();
        QVERIFY(popup->width() >= box.width());
        auto* view = grid ? static_cast<QAbstractItemView*>(box.findChild<QTableView*>())
                          : box.findChild<QListView*>();
        QCoreApplication::processEvents();
        if (popup->width() < screen.width()) {
            QCOMPARE(view->horizontalScrollBar()->maximum(), 0);
        }
        box.hidePopup();

        box.setPopupMaximumHeight(140);
        for (int i = 0; i < 100; ++i) {
            box.addItem(QStringLiteral("Item %1").arg(i));
        }
        box.move(screen.center());
        box.showPopup();
        QVERIFY(popup->height() <= box.popupMaximumHeight());
        QVERIFY(screen.contains(popup->geometry()));
        QTRY_VERIFY(view->verticalScrollBar()->maximum() > 0);
        box.hidePopup();

        box.setItemText(0, QString(10000, QLatin1Char('W')));
        box.move(screen.bottomRight() - QPoint(box.width(), box.height()));
        box.showPopup();
        QCOMPARE(popup->width(), screen.width());
        QVERIFY(screen.contains(popup->geometry()));
        QTRY_VERIFY(view->horizontalScrollBar()->maximum() > 0);
        box.hidePopup();

        box.setItemText(0, QStringLiteral("Short"));
        box.showPopup();
        box.setSearchable(true);
        box.setGridFixedColumns(grid ? 100 : 1);
        QVERIFY(screen.contains(popup->geometry()));
        box.hidePopup();

        box.resize(screen.width() + 100, box.height());
        box.setPopupMaximumHeight(screen.height() * 2);
        box.showPopup();
        QVERIFY(screen.contains(popup->geometry()));
        box.hidePopup();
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
