#ifndef QX_ABSTRACTMODEL_H
#define QX_ABSTRACTMODEL_H

#include "libqx_global.h"
#include <QAbstractItemModel>
#include <QVariant>
#include <functional>

namespace qx {

template<typename T>
class ModelColumn
{
public:
	QString name;
    using RoleFnc = std::function<QVariant(const T* v)>;
	using SetFnc = std::function<void(T* v, const QVariant& val)>;
	QMap<int, RoleFnc> roles;
	SetFnc setd;
    QVariant data(const T& v, int role) const {
        if (roles.contains(role)) {
            return roles.value(role)(&v);
        }
        if (role == Qt::DisplayRole) {
            return data(v, Qt::EditRole);
        }
        return QVariant();
    }
    auto* setFunc(int role, RoleFnc fnc) {
        roles.insert(role, std::move(fnc));
        return this;
    }

	template<typename T2>
    void setBinFunc(int role, std::function<QVariant(T2*)> fnc) {
		roles.insert(role, [fnc](T* v) -> QVariant {
			return fnc(dynamic_cast<T2*>(v));
		});
	}

    static ModelColumn* make(const QString& title, RoleFnc fnc) {
        auto* ret = new ModelColumn();
        ret->name = title;
        ret->roles.insert(Qt::EditRole, std::move(fnc));
        return ret;
    }
};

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
	//bool dropMimeData(const QMimeData *data, Qt::DropAction action,
	//				  int row, int column, const QModelIndex &parent) override;
	Qt::ItemFlags flags(const QModelIndex &index) const override;
    QHash<int, QByteArray> roleNames() const override;
	using QObject::parent;
protected:
	//QAbstractTableModel(QAbstractItemModelPrivate &dd, QObject *parent);
private:
	//Q_DISABLE_COPY(QAbstractTableModel)
	QModelIndex parent(const QModelIndex &) const override;
	bool hasChildren(const QModelIndex &parent) const override;
};

template<typename T>
class TableModel : public AbstractTableModel
{
	using Super = AbstractTableModel;
public:
	explicit TableModel(QObject *parent = nullptr) : Super(parent) {}

protected:
	QVector<ModelColumn<T>*> m_cols;
};

} // namespace qx

#endif // QX_ABSTRACTMODEL_H
