#include "treemodel.h"
#include "../assert.h"
#include "itreemodelitem.h"

namespace qx {
namespace tree {

QX_CATEGORY("qx.tree.model")

TreeModel::~TreeModel() {}

void TreeModel::setRoot(ITreeModelItem *root)
{
    beginResetModel();
    if (_root) {
        delete _root;
    }
    _root = root;
    if (_root) {
        _root->model = this;
        _root->preload();
    }
    endResetModel();
}

QModelIndex TreeModel::index(const ITreeModelItem *item, int column) const
{
    if (!item) {
        return QModelIndex();
    }
    const auto *par = item->parentItem();
    if (!par) {
        return createIndex(0, column, _root);
    }
    ITreeModelItem *itm = const_cast<ITreeModelItem *>(item);
    int row;
    int guess = item->rowGuess;
    if (guess >= 0 && par->childCount() > guess && par->child(guess) == itm) {
        row = guess;
    } else {
        row = par->indexOfChild(itm);
        itm->rowGuess = row;
    }
    return createIndex(row, column, itm);
}

QModelIndex TreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column() != 0)
        return QModelIndex();

    ITreeModelItem *parentItem = getItem(parent);
    if (!parentItem) {
        return QModelIndex();
    }

    ITreeModelItem *childItem = parentItem->child(row);
    if (QX_ASSERT(childItem)) {
        return createIndex(row, column, childItem);
    }
    return QModelIndex();
}

QModelIndex TreeModel::parent(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return QModelIndex();
    }

    ITreeModelItem *childItem = static_cast<ITreeModelItem *>(index.internalPointer());
    ITreeModelItem *parentItem = childItem->parentItem();

    if (parentItem == _root)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int TreeModel::rowCount(const QModelIndex &parent) const
{
    auto *parentItem = getItem(parent);
    return parentItem ? parentItem->childCount() : 0;
}

Qt::ItemFlags TreeModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    return getItem(index)->flags();
}

bool TreeModel::canFetchMore(const QModelIndex &parent) const
{
    auto *item = getItem(parent);
    return item ? item->canLoad() : false;
    //if (auto* itemGroup = dynamic_cast<AbstractPropertyModelGroup*>(item)) {
    //    return itemGroup->canLoad();
    //}
    //return false;
}

void TreeModel::fetchMore(const QModelIndex &parent)
{
    qxInfo() << "Fetching more";
    auto *item = getItem(parent);
    if (item->canLoad())
        item->preload();
    //beginInsertRows(parent, 0, item->childCount() - 1);
    //endInsertRows();
}

void TreeModel::beginInsertItems(ITreeModelItem *parent, int row, int count)
{
    QModelIndex par = index(parent, 0);
    beginInsertRows(par, row, row + count - 1);
}

void TreeModel::endInsertItems()
{
    endInsertRows();
}

void TreeModel::beginRemoveItems(ITreeModelItem *parent, int row, int count)
{
    QX_ASSERT(row >= 0);
    QX_ASSERT(count > 0);
    beginRemoveRows(index(parent, 0), row, row + count - 1);
    /*if (!parent)
        parent = _root;
    // now update the iterators
    for (int i = 0; i < iterators.size(); ++i) {
        for (int j = 0; j < count; j++) {
            QTreeWidgetItem *c = parent->child(row + j);
            iterators[i]->d_func()->ensureValidIterator(c);
        }
    }*/
}
void TreeModel::endRemoveItems()
{
    endRemoveRows();
}

ITreeModelItem *TreeModel::getItem(const QModelIndex &index) const
{
    if (index.isValid()) {
        ITreeModelItem *item = static_cast<ITreeModelItem *>(index.internalPointer());
        if (item)
            return item;
    }
    return _root;
}

void TreeModel ::itemChanged(ITreeModelItem *item)
{
    QModelIndex left = index(item, 0);
    QModelIndex right = index(item, 2 - 1); //TODO
    emit dataChanged(left, right);
}

} // namespace tree
} // namespace qx
