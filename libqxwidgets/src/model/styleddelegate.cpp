#include "styleddelegate.h"

#include <qx/model/modelcolumn.h>

namespace qx {
namespace model {

QWidget* StyledDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
    /*auto* col = index.data(Qt::UserRole).value<qx::model::IModelColumn*>();
    if (col) {
        QLineEdit* editor = new QLineEdit(parent);
        //SelectTagEditor *editor = new SelectTagEditor(parent);
        //editor->populateList();
        return editor;
    }*/
    return Super::createEditor(parent, option, index);

}

void StyledDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
    /* auto* col = index.data(Qt::UserRole).value<qx::model::IModelColumn*>();
    if (col) {
        auto *e = static_cast<QLineEdit*>(editor);
        e->setText(col->name);
        //SelectTagEditor *editor = new SelectTagEditor(parent);
        //editor->populateList();
        return;
    }*/
    return Super::setEditorData(editor, index);

    /*auto value = index.model()->data(index, Qt::EditRole).value<qxxx::ObjectId>();
    auto *e = static_cast<SelectTagEditor*>(editor);
    e->setTagId(value);*/
}

void StyledDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const
{
    Super::setModelData(editor, model, index);
    /* SelectTagEditor *e = static_cast<SelectTagEditor*>(editor);
    //spinBox->interpretText();
    auto value = e->tagId();
    model->setData(index, QVariant::fromValue(value), Qt::EditRole);*/
}

void StyledDelegate::updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
    editor->setGeometry(option.rect);
}

void StyledDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto* col = index.data(Qt::UserRole).value<IModelColumn*>();
    if (col && col->paintDelegate) {
        if (col->paintDelegate->paint(painter, option, index.data(Qt::EditRole))) {
            return;
        }
    }
    Super::paint(painter, option, index);
}

QSize StyledDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto* col = index.data(Qt::UserRole).value<IModelColumn*>();
    if (col && col->paintDelegate) {
        return col->paintDelegate->sizeHint(option);
    }
    return Super::sizeHint(option, index);
}

} // namespace model
} // namespace qx
