#pragma once

#include <QFrame>

class QModelIndex;
class QHideEvent;
class QKeyEvent;
class QLineEdit;
class QListView;
class QTableView;

namespace Gui
{

class LargeComboBox;
class LargeComboBoxFilterModel;
class LargeComboBoxGridModel;

class LargeComboBoxPopup: public QFrame
{
    Q_OBJECT

public:
    explicit LargeComboBoxPopup(LargeComboBox& combo);

    void popup();
    void refresh();

Q_SIGNALS:
    void itemSelected(int sourceRow);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void selectItem(const QModelIndex& index);
    void updatePopupSize();
    bool updateColumnWidths(int availableWidth, int scrollWidth = 0);
    int calculateItemHeight() const;
    int calculateGridColumns() const;
    QRect availablePopupGeometry() const;

    LargeComboBox& m_combo;
    QLineEdit* m_search = nullptr;
    QListView* m_view = nullptr;
    QTableView* m_gridView = nullptr;

    LargeComboBoxFilterModel* m_proxy = nullptr;
    LargeComboBoxGridModel* m_gridModel = nullptr;
};

}  // namespace Gui
