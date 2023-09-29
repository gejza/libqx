#ifndef QX_TREE_TREEMODEL_H
#define QX_TREE_TREEMODEL_H

#include "../model/abstractmodel.h"

namespace qx {
namespace tree {

class ITreeModelItem;

class LIBQX_EXPORT TreeModel : public model::AbstractModel
{
    Q_OBJECT
    using Super = model::AbstractModel;

public:
    using Super::Super;
    ~TreeModel() override;

    void setRoot(ITreeModelItem *root);

    // Basic functionality:
    QModelIndex index(const ITreeModelItem *item, int column) const;
    QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;

    bool canFetchMore(const QModelIndex &parent) const override;
    void fetchMore(const QModelIndex &parent) override;
    //QModelIndex buddy(const QModelIndex &index) const override;

    void beginInsertItems(ITreeModelItem *parent, int row, int count);
    void endInsertItems();
    void beginRemoveItems(ITreeModelItem *parent, int row, int count);
    void endRemoveItems();

    ITreeModelItem *getItem(const QModelIndex &index) const;
    void itemChanged(ITreeModelItem *item);
    ITreeModelItem *root() { return _root; }

private:
    ITreeModelItem *_root = nullptr;
};

} // namespace tree
} // namespace qx

#endif // QX_TREE_TREEMODEL_H
