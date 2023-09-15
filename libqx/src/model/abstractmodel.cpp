#include "abstractmodel.h"
#include <QWidget>
#include <QMetaProperty>

namespace qx {
namespace model {

IModelPaintDelegate::~IModelPaintDelegate() = default;

IModelEditorDelegate::~IModelEditorDelegate()
{

}

bool IModelEditorDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
    editor->metaObject()->userProperty().write(editor, index.data(Qt::EditRole));
    return true;
}

bool IModelEditorDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const
{
    model->setData(index, editor->metaObject()->userProperty().read(editor));
}

AbstractModel::AbstractModel(QObject *parent)
	: QAbstractItemModel(parent)
{
}

//QVariant AbstractModel::headerData(int section, Qt::Orientation orientation, int role) const
//{
//	// FIXME: Implement me!
//}

//bool AbstractModel::setHeaderData(int section, Qt::Orientation orientation, const QVariant &value, int role)
//{
//	if (value != headerData(section, orientation, role)) {
//		// FIXME: Implement me!
//		emit headerDataChanged(orientation, section, section);
//		return true;
//	}
//	return false;
//}

//QModelIndex AbstractModel::index(int row, int column, const QModelIndex &parent) const
//{
//	// FIXME: Implement me!
//}

//QModelIndex AbstractModel::parent(const QModelIndex &index) const
//{
//	// FIXME: Implement me!
//}

//int AbstractModel::rowCount(const QModelIndex &parent) const
//{
//	if (!parent.isValid())
//		return 0;

//	// FIXME: Implement me!
//}

//int AbstractModel::columnCount(const QModelIndex &parent) const
//{
//	if (!parent.isValid())
//		return 0;

//	// FIXME: Implement me!
//}

//bool AbstractModel::hasChildren(const QModelIndex &parent) const
//{
//	// FIXME: Implement me!
//}

//bool AbstractModel::canFetchMore(const QModelIndex &parent) const
//{
//	// FIXME: Implement me!
//	return false;
//}

//void AbstractModel::fetchMore(const QModelIndex &parent)
//{
//	// FIXME: Implement me!
//}

//QVariant AbstractModel::data(const QModelIndex &index, int role) const
//{
//	if (!index.isValid())
//		return QVariant();

//	// FIXME: Implement me!
//	return QVariant();
//}

//bool AbstractModel::setData(const QModelIndex &index, const QVariant &value, int role)
//{
//	if (data(index, role) != value) {
//		// FIXME: Implement me!
//		emit dataChanged(index, index, QVector<int>() << role);
//		return true;
//	}
//	return false;
//}

//Qt::ItemFlags AbstractModel::flags(const QModelIndex &index) const
//{
//	if (!index.isValid())
//		return Qt::NoItemFlags;

//	return Qt::ItemIsEditable; // FIXME: Implement me!
//}

//bool AbstractModel::insertRows(int row, int count, const QModelIndex &parent)
//{
//	beginInsertRows(parent, row, row + count - 1);
//	// FIXME: Implement me!
//	endInsertRows();
//}

//bool AbstractModel::insertColumns(int column, int count, const QModelIndex &parent)
//{
//	beginInsertColumns(parent, column, column + count - 1);
//	// FIXME: Implement me!
//	endInsertColumns();
//}

//bool AbstractModel::removeRows(int row, int count, const QModelIndex &parent)
//{
//	beginRemoveRows(parent, row, row + count - 1);
//	// FIXME: Implement me!
//	endRemoveRows();
//}

//bool AbstractModel::removeColumns(int column, int count, const QModelIndex &parent)
//{
//	beginRemoveColumns(parent, column, column + count - 1);
//	// FIXME: Implement me!
//	endRemoveColumns();
//}

AbstractTableModel::AbstractTableModel(QObject *parent)
	: Super(parent)
{

}

QModelIndex AbstractTableModel::index(int row, int column, const QModelIndex &parent) const
{
	return hasIndex(row, column, parent) ? createIndex(row, column) : QModelIndex();
}

QModelIndex AbstractTableModel::sibling(int row, int column, const QModelIndex &) const
{
	return index(row, column);
}

Qt::ItemFlags AbstractTableModel::flags(const QModelIndex &index) const
{
	Qt::ItemFlags f = Super::flags(index);
	if (index.isValid())
        f |= Qt::ItemNeverHasChildren;
    if (auto* col = getColumn(index.column())) {
        f |= col->flags();
    }
    return f;
}

QHash<int, QByteArray> AbstractTableModel::roleNames() const
{
    return {{Qt::DisplayRole, "display"}};
}

QVariant AbstractTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal)
        return QVariant();
    if (role == Qt::EditRole) {
        if (auto* col = getColumn(section)) {
            return col->name;
        }
    }
    if (role == Qt::DisplayRole) {
        return headerData(section, orientation, Qt::EditRole);
    }
    return QVariant();
}

QModelIndex AbstractTableModel::parent(const QModelIndex &) const
{
	return QModelIndex();
}

bool AbstractTableModel::hasChildren(const QModelIndex &parent) const
{
	if (!parent.isValid())
		return rowCount(parent) > 0 && columnCount(parent) > 0;
	return false;
}

} // namespace model
} // namespace qx
