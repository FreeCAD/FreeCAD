#include "LargeComboBox.h"
#include "LargeComboBoxPopup.h"

using namespace Gui;

LargeComboBox::LargeComboBox(QWidget* parent)
    : QComboBox(parent)
    , m_popup(new LargeComboBoxPopup(*this))
{
    connect(m_popup, &LargeComboBoxPopup::itemSelected, this, [this](int sourceRow) {
        if (sourceRow < 0 || sourceRow >= count()) {
            return;
        }

        setCurrentIndex(sourceRow);
        hidePopup();
        Q_EMIT activated(sourceRow);
    });
}

int LargeComboBox::gridRowCount() const
{
    return m_gridRowCount;
}

void LargeComboBox::setGridRowCount(int count)
{
    m_gridRowCount = count > 0 ? count : 10;
}

bool LargeComboBox::isPopupShown() const
{
    return m_popup->isVisible();
}

bool LargeComboBox::isSearchable() const
{
    return m_searchable;
}

void LargeComboBox::setSearchable(bool searchable)
{
    if (m_searchable == searchable) {
        return;
    }

    m_searchable = searchable;

    m_popup->refresh();

    Q_EMIT searchableChanged(searchable);
}

bool LargeComboBox::isGrid() const
{
    return m_grid;
}

void LargeComboBox::setGrid(bool grid)
{
    if (m_grid == grid) {
        return;
    }

    m_grid = grid;

    m_popup->refresh();

    Q_EMIT gridChanged(grid);
}

int LargeComboBox::popupMaximumHeight() const
{
    return m_popupMaximumHeight;
}

void LargeComboBox::setPopupMaximumHeight(int height)
{
    height = qMax(100, height);

    if (m_popupMaximumHeight == height) {
        return;
    }

    m_popupMaximumHeight = height;
    m_popup->refresh();
}

void LargeComboBox::showPopup()
{
    m_popup->popup();
}

void LargeComboBox::hidePopup()
{
    m_popup->hide();
    QComboBox::hidePopup();
}

int LargeComboBox::gridFixedColumns() const
{
    return m_gridFixedColumns;
}

void LargeComboBox::setGridFixedColumns(int columns)
{
    if (columns < 1) {
        columns = -1;
    }

    if (m_gridFixedColumns == columns) {
        return;
    }

    m_gridFixedColumns = columns;

    m_popup->refresh();
}

bool LargeComboBox::popupScrollBar() const
{
    return m_popupScrollBar;
}

void LargeComboBox::setPopupScrollBar(bool enabled)
{
    if (m_popupScrollBar == enabled) {
        return;
    }

    m_popupScrollBar = enabled;

    m_popup->refresh();
}
