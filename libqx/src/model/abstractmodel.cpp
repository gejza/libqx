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
    return model->setData(index, editor->metaObject()->userProperty().read(editor));
}

AbstractModel::AbstractModel(QObject *parent)
	: QAbstractItemModel(parent)
{
}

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
