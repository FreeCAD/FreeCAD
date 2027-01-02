#pragma once

#include <QAbstractTableModel>

class QAbstractItemModel;

namespace Gui
{

class LargeComboBoxGridModel: public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit LargeComboBoxGridModel(QAbstractItemModel& source, QObject* parent = nullptr);

    void setGridSize(int rows, int columns);

    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    QModelIndex sourceIndex(const QModelIndex& index) const;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    QAbstractItemModel& m_sourceModel;
    int m_columns = 1;
    int m_rows = 0;
};

}  // namespace Gui
