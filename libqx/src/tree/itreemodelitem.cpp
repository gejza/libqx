#include "itreemodelitem.h"
#include "qnamespace.h"
#include "treemodel.h"

namespace qx {
namespace tree {

ITreeModelItem::ITreeModelItem() {}

ITreeModelItem::~ITreeModelItem() {}

TreeModel *ITreeModelItem::treeModel() const
{
    if (model) {
        return model;
    }
    if (m_parentItem) {
        return m_parentItem->treeModel();
    }
    return nullptr;
}

ITreeModelItem *ITreeModelItem::child(int row) const
{
    return m_childItems.at(row);
}

int ITreeModelItem::indexOfChild(ITreeModelItem *child) const
{
    return m_childItems.indexOf(child);
}

int ITreeModelItem::row() const
{
    if (m_parentItem)
        return m_parentItem->indexOfChild(const_cast<ITreeModelItem *>(this));

    return 0;
}

void ITreeModelItem::clear()
{
    auto *model = treeModel();
    if (model)
        model->beginRemoveItems(this, 0, m_childItems.size());
    qDeleteAll(m_childItems);
    m_childItems.clear();
    if (model)
        model->endRemoveItems();
    m_loaded = false;
}

bool ITreeModelItem::setValue(const QVariant &value)
{
    emitDataChanged();
    return false;
}

Qt::ItemFlags ITreeModelItem::flags() const
{
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

void ITreeModelItem::joinChild(ITreeModelItem *child)
{
    addChildren({child});
    child->preload();
}

void ITreeModelItem::addChildren(const QList<ITreeModelItem *> &children)
{
    for (int i = 0; i < children.count(); ++i) {
        children.at(i)->m_parentItem = this;
        children.at(i)->rowGuess = m_childItems.size() + i;
    }
    auto *model = treeModel();
    if (model)
        model->beginInsertItems(this, m_childItems.size(), children.size());
    m_childItems.append(children);
    if (model)
        model->endInsertItems();
}

ITreeModelItem *ITreeModelItem::takeChild(int row)
{
    auto *model = treeModel();
    if (model)
        model->beginRemoveItems(this, row, 1);
    auto *ch = m_childItems.takeAt(row);
    ch->m_parentItem = nullptr;
    //delete ch;
    if (model)
        model->endRemoveItems();
    return ch;
}

void ITreeModelItem::emitDataChanged()
{
    itemChanged();
}

void ITreeModelItem::itemChanged()
{
    if (auto *model = treeModel())
        model->itemChanged(this);
}

} // namespace tree
} // namespace qx
