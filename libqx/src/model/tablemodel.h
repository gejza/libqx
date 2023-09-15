#ifndef QX_MODEL_TABLEMODEL_H
#define QX_MODEL_TABLEMODEL_H

#include "abstractmodel.h"

namespace qx {
namespace model {

template<typename T>
class TableModel : public AbstractTableModel
{
    using Super = AbstractTableModel;
public:
    using Column = ModelColumn<T>;
    using DataType = T;

    explicit TableModel(QObject *parent = nullptr) : Super(parent) {}
    ~TableModel() override {
        qDeleteAll(m_cols);
    }

    void addColumn(Column* col) {
        beginInsertColumns(QModelIndex(), m_cols.size(), m_cols.size());
        m_cols.append(col);
        endInsertColumns();
    }

    // Basic functionality:
    int columnCount(const QModelIndex &parent = QModelIndex()) const override final {
        if (parent.isValid())
            return 0;
        return m_cols.count();
    }

    virtual T fetchRow(int row) const = 0;

    // Basic functionality:
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override final
    {
        if (!index.isValid())
            return QVariant();

        auto* col = columnAt(index.column());
        if (!col) {
            return QVariant();
        }
        if (role == ColumnRole) {
            return QVariant::fromValue(static_cast<qx::model::IModelColumn*>(col));
        }
        if (role == PaintDelegateRole) {
            return QVariant::fromValue(col->paintDelegate);
        }

        auto vp = fetchRow(index.row());
        if (vp) {
            return col->data(vp, role);
        }
        return QVariant();
    }
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override final
    {
        if (!index.isValid())
            return false;
        auto* col = columnAt(index.column());
        if (!col) {
            return false;
        }
        auto vp = fetchRow(index.row());
        if (vp) {
            return col->setData(vp, value, role);
        }
        return false;
    }
    IModelColumn* getColumn(int col) const override {
        return m_cols.value(col, nullptr);
    }
protected:
    Column* columnAt(int index) const { return m_cols.at(index);}

    QVector<Column*> m_cols;
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_TABLEMODEL_H
