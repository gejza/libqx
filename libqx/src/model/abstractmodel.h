#ifndef QX_MODEL_ABSTRACTMODEL_H
#define QX_MODEL_ABSTRACTMODEL_H

#include "modelcolumn.h"
#include <QAbstractItemModel>
#include <QVariant>
#include <functional>

namespace qx {
namespace model {

class LIBQX_EXPORT AbstractModel : public QAbstractItemModel
{
	Q_OBJECT

	using Super = QAbstractItemModel;
public:
	explicit AbstractModel(QObject *parent = nullptr);

	// Header:
//	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

	//bool setHeaderData(int section, Qt::Orientation orientation, const QVariant &value, int role = Qt::EditRole) override;

	// Basic functionality:
//	QModelIndex index(int row, int column,
//					  const QModelIndex &parent = QModelIndex()) const override;
//	QModelIndex parent(const QModelIndex &index) const override;

	//int rowCount(const QModelIndex &parent = QModelIndex()) const override;
//	int columnCount(const QModelIndex &parent = QModelIndex()) const override;

	// Fetch data dynamically:
//	bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;

//	bool canFetchMore(const QModelIndex &parent) const override;
//	void fetchMore(const QModelIndex &parent) override;

//	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

	// Editable:
//	bool setData(const QModelIndex &index, const QVariant &value,
//				 int role = Qt::EditRole) override;

//	Qt::ItemFlags flags(const QModelIndex& index) const override;

	// Add data:
//	bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
//	bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex()) override;

	// Remove data:
//	bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
//	bool removeColumns(int column, int count, const QModelIndex &parent = QModelIndex()) override;

private:
};

class LIBQX_EXPORT AbstractTableModel : public AbstractModel
{
	Q_OBJECT

	using Super = AbstractModel;
public:
	explicit AbstractTableModel(QObject *parent = nullptr);

	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex sibling(int row, int column, const QModelIndex &) const override;
	Qt::ItemFlags flags(const QModelIndex &index) const override;
    QHash<int, QByteArray> roleNames() const override;
	using QObject::parent;

    virtual IModelColumn* getColumn(int col) const = 0;

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override final;

private:
    Q_DISABLE_COPY(AbstractTableModel)
	QModelIndex parent(const QModelIndex &) const override;
	bool hasChildren(const QModelIndex &parent) const override;
};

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
        if (role == Qt::UserRole) {
            return QVariant::fromValue(static_cast<qx::model::IModelColumn*>(col));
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

#endif // QX_MODEL_ABSTRACTMODEL_H
