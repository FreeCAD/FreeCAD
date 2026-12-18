#include "LargeComboBoxPopup.h"
#include "LargeComboBox.h"
#include "LargeComboBoxGridModel.h"
#include "LargeComboBoxFilterModel.h"

#include <QAbstractItemModel>
#include <QFrame>
#include <QGuiApplication>
#include <QHideEvent>
#include <QKeyEvent>
#include <QLineEdit>
#include <QListView>
#include <QScreen>
#include <QStyle>
#include <QAbstractItemDelegate>
#include <QStyleOptionViewItem>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QTableView>

using namespace Gui;

LargeComboBoxPopup::LargeComboBoxPopup(LargeComboBox& combo)
    : QFrame(&combo, Qt::Popup | Qt::FramelessWindowHint)
    , m_combo(combo)
{
    setObjectName(QStringLiteral("FreeCADLargeComboBoxPopup"));

    setFrameShape(QFrame::StyledPanel);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(2);

    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(tr("Search..."));
    m_search->setClearButtonEnabled(true);

    m_view = new QListView(this);
    m_gridView = new QTableView(this);
    QAbstractItemView* views[] = {m_view, m_gridView};
    for (auto* view : views) {
        view->setSelectionMode(QAbstractItemView::SingleSelection);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        view->setVerticalScrollMode(QAbstractItemView::ScrollPerItem);
        view->setEditTriggers(QAbstractItemView::NoEditTriggers);
        connect(view, &QAbstractItemView::clicked, this, &LargeComboBoxPopup::selectItem);
        connect(view, &QAbstractItemView::activated, this, &LargeComboBoxPopup::selectItem);
    }

    m_gridView->setShowGrid(false);
    m_gridView->setWordWrap(false);
    m_gridView->setCornerButtonEnabled(false);

    m_gridView->horizontalHeader()->hide();
    m_gridView->verticalHeader()->hide();

    m_gridView->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);

    m_gridView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

    m_proxy = new LargeComboBoxFilterModel(this);

    m_view->setModel(m_proxy);

    m_gridModel = new LargeComboBoxGridModel(*m_proxy, this);
    m_gridView->setModel(m_gridModel);

    layout->addWidget(m_search);
    layout->addWidget(m_view);
    layout->addWidget(m_gridView);

    connect(m_search, &QLineEdit::textChanged, this, [this](const QString& text) {
        m_proxy->setSearchText(text);
        if (!isVisible()) {
            return;
        }
        if (m_combo.isGrid()) {
            // Keep the grid dimensions stable while typing.
            updateColumnWidths(m_gridView->viewport()->width());
            m_gridView->viewport()->update();
            m_gridView->setCurrentIndex(m_gridModel->index(0, 0));
        }
        else {
            m_view->setCurrentIndex(m_proxy->index(0, 0));
        }
    });
}

void LargeComboBoxPopup::selectItem(const QModelIndex& index)
{
    if (!isVisible()) {
        return;
    }
    const auto proxyIndex = index.model() == m_gridModel ? m_gridModel->sourceIndex(index) : index;
    const auto sourceIndex = m_proxy->mapToSource(proxyIndex);
    if (sourceIndex.isValid()) {
        Q_EMIT itemSelected(sourceIndex.row());
    }
}

int LargeComboBoxPopup::calculateItemHeight() const
{
    if (m_combo.isGrid()) {
        return m_gridView->fontMetrics().height() + 8;
    }
    const int height = m_view->sizeHintForRow(0);
    return height > 0 ? height : m_view->fontMetrics().height() + 8;
}

int LargeComboBoxPopup::calculateGridColumns() const
{
    if (m_combo.gridFixedColumns() > 0) {
        return m_combo.gridFixedColumns();
    }
    const int rows = m_combo.gridRowCount();
    return qMax(1, (m_proxy->rowCount() + rows - 1) / rows);
}

void LargeComboBoxPopup::refresh()
{
    if (isVisible()) {
        updatePopupSize();
    }
}

void LargeComboBoxPopup::updatePopupSize()
{
    const bool grid = m_combo.isGrid();
    m_search->setVisible(m_combo.isSearchable());
    m_view->setVisible(!grid);
    m_gridView->setVisible(grid);
    QAbstractItemView* view = m_view;
    if (grid) {
        view = m_gridView;
        const int columns = calculateGridColumns();
        m_gridModel->setGridSize((m_proxy->rowCount() + columns - 1) / columns, columns);
    }

    const int rows = view->model()->rowCount();
    const int itemHeight = calculateItemHeight();
    const QMargins margins = layout()->contentsMargins();
    const int searchHeight = m_combo.isSearchable() ? m_search->sizeHint().height() : 0;
    const int wantedHeight = searchHeight + (m_combo.isSearchable() ? 2 : 1) * layout()->spacing()
        + rows * itemHeight + view->frameWidth() * 2 + margins.top() + margins.bottom();
    const int screenHeight = availablePopupHeight();
    const bool scroll = m_combo.popupScrollBar() || wantedHeight > screenHeight;
    view->setVerticalScrollBarPolicy(scroll ? Qt::ScrollBarAsNeeded : Qt::ScrollBarAlwaysOff);
    setFixedHeight(
        scroll ? qMin(wantedHeight, qMin(m_combo.popupMaximumHeight(), screenHeight)) : wantedHeight
    );

    if (grid) {
        m_gridView->verticalHeader()->setDefaultSectionSize(itemHeight);
        m_gridView->verticalHeader()->setMinimumSectionSize(itemHeight);
    }
    const int scrollWidth = height() < wantedHeight
        ? view->style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, view)
        : 0;
    updateColumnWidths(0, scrollWidth);
}

void LargeComboBoxPopup::updateColumnWidths(int availableWidth, int scrollWidth)
{
    const bool grid = m_combo.isGrid();
    QAbstractItemView* view = m_view;
    if (grid) {
        view = m_gridView;
    }
    const int columns = grid ? m_gridModel->columnCount() : 1;
    const int rows = view->model()->rowCount();
    QStyleOptionViewItem option;
    option.initFrom(view);
    QVector<int> widths(columns, 0);
    int contentWidth = 0;
    for (int column = 0; column < columns; ++column) {
        for (int row = 0; row < rows; ++row) {
            const auto index = view->model()->index(row, column);
            const auto size = view->itemDelegate()->sizeHint(option, index);
            widths[column] = qMax(widths[column], size.width());
        }
        contentWidth += widths[column];
    }
    const auto margins = layout()->contentsMargins();
    const int frame = view->frameWidth() * 2 + margins.left() + margins.right();
    const int viewWidth = contentWidth + frame + scrollWidth;
    if (!availableWidth) {
        const int searchWidth = m_combo.isSearchable()
            ? m_search->sizeHint().width() + margins.left() + margins.right()
            : 0;
        setFixedWidth(qMax(viewWidth, searchWidth));
        availableWidth = width() - frame - scrollWidth;
    }
    if (grid) {
        widths.last() += qMax(0, availableWidth - contentWidth);
        for (int column = 0; column < columns; ++column) {
            m_gridView->setColumnWidth(column, qMax(1, widths[column]));
        }
    }
}

void LargeComboBoxPopup::popup()
{
    m_proxy->setSourceModel(m_combo.model());
    updatePopupSize();

    const auto current = m_proxy->mapFromSource(m_combo.model()->index(m_combo.currentIndex(), 0));
    if (current.isValid()) {
        if (m_combo.isGrid()) {
            const int rows = m_gridModel->rowCount();
            const auto cell = m_gridModel->index(current.row() % rows, current.row() / rows);
            m_gridView->setCurrentIndex(cell);
            m_gridView->scrollTo(cell, QAbstractItemView::PositionAtCenter);
        }
        else {
            m_view->setCurrentIndex(current);
            m_view->scrollTo(current, QAbstractItemView::PositionAtCenter);
        }
    }

    const QPoint comboTopLeft = m_combo.mapToGlobal(QPoint(0, 0));
    const QPoint comboBottomLeft = m_combo.mapToGlobal(QPoint(0, m_combo.height()));

    QScreen* screen = QGuiApplication::screenAt(comboBottomLeft);

    if (!screen) {
        screen = QGuiApplication::primaryScreen();
    }

    QPoint position = comboBottomLeft;

    if (screen) {
        const QRect available = screen->availableGeometry();

        if (position.y() + height() > available.bottom()) {
            position.setY(comboTopLeft.y() - height());
        }

        if (position.x() + width() > available.right()) {
            position.setX(available.right() - width());
        }

        if (position.x() < available.left()) {
            position.setX(available.left());
        }
    }

    move(position);

    show();
    raise();

    if (m_combo.isSearchable()) {
        m_search->setFocus(Qt::PopupFocusReason);
        m_search->selectAll();
    }
    else if (m_combo.isGrid()) {
        m_gridView->setFocus(Qt::PopupFocusReason);
    }
    else {
        m_view->setFocus(Qt::PopupFocusReason);
    }
}

void LargeComboBoxPopup::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        selectItem(m_combo.isGrid() ? m_gridView->currentIndex() : m_view->currentIndex());
        return;
    }

    if (event->key() == Qt::Key_Escape) {
        hide();
        return;
    }

    if (m_combo.isSearchable() && !event->text().isEmpty() && !event->text().at(0).isSpace()) {
        const QString text = m_search->text() + event->text();

        m_search->setText(text);
        m_search->setCursorPosition(text.size());

        return;
    }

    QFrame::keyPressEvent(event);
}

void LargeComboBoxPopup::hideEvent(QHideEvent* event)
{
    QFrame::hideEvent(event);
    m_search->clear();
}

int LargeComboBoxPopup::availablePopupHeight() const
{
    const QPoint topLeft = m_combo.mapToGlobal(QPoint(0, 0));
    const QPoint bottomLeft = m_combo.mapToGlobal(QPoint(0, m_combo.height()));

    QScreen* screen = QGuiApplication::screenAt(bottomLeft);

    if (!screen) {
        screen = QGuiApplication::primaryScreen();
    }

    if (!screen) {
        return m_combo.popupMaximumHeight();
    }

    const QRect available = screen->availableGeometry();

    const int spaceBelow = available.bottom() - bottomLeft.y();
    const int spaceAbove = topLeft.y() - available.top();

    return qMax(1, qMax(spaceBelow, spaceAbove));
}
