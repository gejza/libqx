#ifndef QX_TREE_ITREEMODELITEM_H
#define QX_TREE_ITREEMODELITEM_H

#include "../libqx_global.h"

#include <QList>

namespace qx {
namespace model {
class IModelPaintDelegate;
class IModelEditorDelegate;
} // namespace model
namespace tree {
class TreeModel;

class LIBQX_EXPORT ITreeModelItem
{
public:
    explicit ITreeModelItem();
    virtual ~ITreeModelItem();

    TreeModel *treeModel() const;

    ITreeModelItem *parentItem() const { return m_parentItem; }
    template<typename T>
    T *parentCast()
    {
        return dynamic_cast<T *>(m_parentItem);
    }
    template<typename T>
    const T *parentCast() const
    {
        return dynamic_cast<const T *>(m_parentItem);
    }

    ITreeModelItem *child(int row) const;
    int childCount() const { return m_childItems.count(); }
    int indexOfChild(ITreeModelItem *child) const;
    int row() const;

    virtual void clear();
    virtual void preload() {}
    virtual bool hasValue() const { return false; }
    virtual QVariant data(int column, int role) const = 0;
    virtual bool setValue(const QVariant &value);
    virtual Qt::ItemFlags flags() const;
    virtual QString name() const = 0;
    virtual QVariant value(int role) const = 0;
    //protected:
    void joinChild(ITreeModelItem *child);
    virtual void prepare() {}
    void addChildren(const QList<ITreeModelItem *> &children);
    ITreeModelItem *takeChild(int row);

    //virtual void contextMenu(QMenu* menu) {}

    model::IModelPaintDelegate *paintDelegate = nullptr;
    model::IModelEditorDelegate *editorDelegate = nullptr;
    //QMetaType mt;

    bool canLoad() const { return !m_loaded; }

    int rowGuess = -1;

    TreeModel *model = nullptr;

protected:
    void emitDataChanged();

private:
    void itemChanged();

private:
    bool m_loaded = false;
    ITreeModelItem *m_parentItem = nullptr;
    QList<ITreeModelItem *> m_childItems;
};

} // namespace tree
} // namespace qx

#endif // QX_TREE_ITREEMODELITEM_H
