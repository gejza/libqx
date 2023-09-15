#ifndef QX_MODEL_STYLEDDELEGATE_H
#define QX_MODEL_STYLEDDELEGATE_H

#include "../libqxwidgets_global.h"
#include <QStyledItemDelegate>

namespace qx {
namespace model {
class IModelColumn;

class LIBQXWIDGETS_EXPORT StyledDelegate : public QStyledItemDelegate
{
    Q_OBJECT
    using Super = QStyledItemDelegate;
public:
    using Super::Super;

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override;

    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                              const QModelIndex &index) const override;

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;

    QSize sizeHint(const QStyleOptionViewItem &option,
                   const QModelIndex &index) const override;
protected:
    IModelColumn* getColumn(const QModelIndex &index) const;
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_STYLEDDELEGATE_H
