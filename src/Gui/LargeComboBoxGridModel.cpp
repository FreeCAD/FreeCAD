#include "LargeComboBoxGridModel.h"

#include <QAbstractItemModel>

using namespace Gui;

LargeComboBoxGridModel::LargeComboBoxGridModel(QAbstractItemModel& source, QObject* parent)
    : QAbstractTableModel(parent)
    , m_sourceModel(source)
{}

void LargeComboBoxGridModel::setGridSize(int rows, int columns)
{
    beginResetModel();
    m_rows = rows;
    m_columns = columns;
    endResetModel();
}

int LargeComboBoxGridModel::columnCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : m_columns;
}

int LargeComboBoxGridModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : m_rows;
}

QModelIndex LargeComboBoxGridModel::sourceIndex(const QModelIndex& index) const
{
    if (!index.isValid()) {
        return QModelIndex();
    }

    const int sourceRow = index.column() * m_rows + index.row();

    if (sourceRow < 0 || sourceRow >= m_sourceModel.rowCount()) {
        return QModelIndex();
    }

    return m_sourceModel.index(sourceRow, 0);
}

QVariant LargeComboBoxGridModel::data(const QModelIndex& index, int role) const
{
    const QModelIndex sourceIndexValue = sourceIndex(index);

    if (!sourceIndexValue.isValid()) {
        return QVariant();
    }

    return m_sourceModel.data(sourceIndexValue, role);
}

Qt::ItemFlags LargeComboBoxGridModel::flags(const QModelIndex& index) const
{
    const QModelIndex sourceIndexValue = sourceIndex(index);

    if (!sourceIndexValue.isValid()) {
        return Qt::NoItemFlags;
    }

    return m_sourceModel.flags(sourceIndexValue);
}

QHash<int, QByteArray> LargeComboBoxGridModel::roleNames() const
{
    return m_sourceModel.roleNames();
}
