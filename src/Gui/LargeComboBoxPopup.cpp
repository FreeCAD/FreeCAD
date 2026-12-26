#include "LargeComboBoxPopup.h"
#include "LargeComboBox.h"
#include "LargeComboBoxGridModel.h"
#include "LargeComboBoxFilterModel.h"

#include <QAbstractItemModel>
#include <QApplication>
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
    layout->setSizeConstraint(QLayout::SetNoConstraint);

    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(tr("Search..."));
    m_search->setClearButtonEnabled(true);
    m_search->installEventFilter(this);

    m_view = new QListView(this);
    m_gridView = new QTableView(this);
    QAbstractItemView* views[] = {m_view, m_gridView};
    for (auto* view : views) {
        view->setSelectionMode(QAbstractItemView::SingleSelection);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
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
    if (sourceIndex.isValid() && (sourceIndex.flags() & Qt::ItemIsEnabled)
        && (sourceIndex.flags() & Qt::ItemIsSelectable)) {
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
    int wantedHeight = searchHeight + (m_combo.isSearchable() ? 2 : 1) * layout()->spacing()
        + rows * itemHeight + (frameWidth() + view->frameWidth()) * 2 + margins.top()
        + margins.bottom();
    const QRect available = availablePopupGeometry();
    const QPoint topLeft = m_combo.mapToGlobal(QPoint(0, 0));
    const int below = available.bottom() + 1 - topLeft.y() - m_combo.height();
    const int above = topLeft.y() - available.top();
    const int heightLimit
        = qMin(m_combo.popupMaximumHeight(), qBound(1, qMax(below, above), available.height()));
    const int scrollExtent = view->style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, view);
    bool verticalScroll = wantedHeight > heightLimit;
    const bool horizontalScroll = updateColumnWidths(0, verticalScroll ? scrollExtent : 0);
    if (horizontalScroll) {
        wantedHeight += scrollExtent;
        if (!verticalScroll && wantedHeight > heightLimit) {
            verticalScroll = true;
            updateColumnWidths(0, scrollExtent);
        }
    }
    view->setVerticalScrollBarPolicy(
        verticalScroll || m_combo.popupScrollBar() ? Qt::ScrollBarAsNeeded : Qt::ScrollBarAlwaysOff
    );
    setFixedHeight(qMin(wantedHeight, heightLimit));

    if (grid) {
        m_gridView->verticalHeader()->setDefaultSectionSize(itemHeight);
        m_gridView->verticalHeader()->setMinimumSectionSize(itemHeight);
    }

    QPoint position = topLeft + QPoint(0, m_combo.height());
    if (position.y() + height() > available.bottom() + 1) {
        position.setY(topLeft.y() - height());
    }
    position.setX(qBound(available.left(), position.x(), available.right() + 1 - width()));
    position.setY(qBound(available.top(), position.y(), available.bottom() + 1 - height()));
    move(position);
}

bool LargeComboBoxPopup::updateColumnWidths(int availableWidth, int scrollWidth)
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
    QVector<int> widths(columns, grid ? m_gridView->horizontalHeader()->minimumSectionSize() : 0);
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
    const int frame = (frameWidth() + view->frameWidth()) * 2 + margins.left() + margins.right();
    const int viewWidth = contentWidth + frame + scrollWidth;
    if (!availableWidth) {
        const int searchWidth = m_combo.isSearchable()
            ? m_search->sizeHint().width() + margins.left() + margins.right() + frameWidth() * 2
            : 0;
        const int wantedWidth = qMax(m_combo.width(), qMax(viewWidth, searchWidth));
        setFixedWidth(qMin(wantedWidth, availablePopupGeometry().width()));
        availableWidth = width() - frame - scrollWidth;
    }
    if (grid) {
        widths.last() += qMax(0, availableWidth - contentWidth);
        for (int column = 0; column < columns; ++column) {
            m_gridView->setColumnWidth(column, qMax(1, widths[column]));
        }
    }
    return contentWidth > availableWidth;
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

bool LargeComboBoxPopup::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_search && event->type() == QEvent::KeyPress) {
        auto* key = static_cast<QKeyEvent*>(event);
        switch (key->key()) {
            case Qt::Key_Up:
            case Qt::Key_Down:
            case Qt::Key_PageUp:
            case Qt::Key_PageDown:
                QApplication::sendEvent(
                    m_combo.isGrid() ? static_cast<QWidget*>(m_gridView) : m_view,
                    key
                );
                return true;
            default:
                break;
        }
    }
    return QFrame::eventFilter(watched, event);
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

QRect LargeComboBoxPopup::availablePopupGeometry() const
{
    QScreen* screen = QGuiApplication::screenAt(m_combo.mapToGlobal(m_combo.rect().center()));
    if (!screen) {
        screen = m_combo.screen();
    }
    if (!screen) {
        screen = QGuiApplication::primaryScreen();
    }
    return screen ? screen->availableGeometry()
                  : QRect(
                        m_combo.mapToGlobal(QPoint(0, 0)),
                        QSize(m_combo.width(), m_combo.popupMaximumHeight())
                    );
}
