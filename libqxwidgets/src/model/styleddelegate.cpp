#include "styleddelegate.h"

#include <qx/model/abstractmodel.h>
#include <qx/model/modelcolumn.h>

namespace qx {
namespace model {

QWidget* StyledDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
    auto* del = index.data(AbstractModel::EditorDelegateRole).value<IModelEditorDelegate*>();
    if (del) {
        QWidget* e = del->createEditor(parent, option, index);
        if (e) {
            return e;
        }
    }
    auto* col = getColumn(index);
    if (col && col->editorDelegate) {
        QWidget* e = col->editorDelegate->createEditor(parent, option, index);
        if (e) {
            return e;
        }
    }
    return Super::createEditor(parent, option, index);

}

void StyledDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
    auto* del = index.data(AbstractModel::EditorDelegateRole).value<IModelEditorDelegate*>();
    if (del) {
        del->setEditorData(editor, index);
        return;
    }
    auto* col = getColumn(index);
    if (col && col->editorDelegate) {
        if (col->editorDelegate->setEditorData(editor, index)) {
            return;
        }
    }
    return Super::setEditorData(editor, index);
}

void StyledDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const
{
    auto* del = index.data(AbstractModel::EditorDelegateRole).value<IModelEditorDelegate*>();
    if (del) {
        del->setModelData(editor, model, index);
        return;
    }
    auto* col = getColumn(index);
    if (col && col->editorDelegate) {
        if (col->editorDelegate->setModelData(editor, model, index)) {
            return;
        }
    }
    Super::setModelData(editor, model, index);
}

void StyledDelegate::updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
    editor->setGeometry(option.rect);
}

void StyledDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto* del = index.data(AbstractModel::PaintDelegateRole).value<IModelPaintDelegate*>();
    if (del) {
        if (del->paint(painter, option, index.data(Qt::EditRole))) {
            return;
        }
    }
    auto* col = getColumn(index);
    if (col && col->paintDelegate) {
        if (col->paintDelegate->paint(painter, option, index.data(Qt::EditRole))) {
            return;
        }
    }
    Super::paint(painter, option, index);
}

QSize StyledDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto* del = index.data(AbstractModel::PaintDelegateRole).value<IModelPaintDelegate*>();
    if (del) {
        return del->sizeHint(option);
    }
    auto* col = getColumn(index);
    if (col && col->paintDelegate) {
        return col->paintDelegate->sizeHint(option);
    }
    return Super::sizeHint(option, index);
}

IModelColumn* StyledDelegate::getColumn(const QModelIndex& index) const
{
    auto* col = index.data(AbstractModel::ColumnRole).value<IModelColumn*>();
    return col;
}

} // namespace model
} // namespace qx
