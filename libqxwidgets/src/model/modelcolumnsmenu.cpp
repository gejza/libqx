#include "modelcolumnsmenu.h"

#include <QHeaderView>
#include <QKeyEvent>

namespace qx {
namespace model {

ModelColumnsMenu::ModelColumnsMenu(QHeaderView* parent)
    : Super(parent)
{
    connect(this, &ModelColumnsMenu::aboutToShow, this, &ModelColumnsMenu::prepareMenu);
}

void ModelColumnsMenu::prepareMenu() {
    QHeaderView* header_view = header();

    for (int i = 0; i < header_view->count(); i++) {
        QAction* act = addAction(header_view->model()->headerData(i, Qt::Horizontal, Qt::EditRole).toString());

        act->setData(i);
        act->setCheckable(true);
        act->setChecked(!header_view->isSectionHidden(i));

        connect(act, &QAction::toggled, this, &ModelColumnsMenu::actionTriggered);
    }
}

void ModelColumnsMenu::actionTriggered(bool toggle) {
    auto* send_act = qobject_cast<QAction*>(sender());

    header()->setSectionHidden(send_act->data().toInt(), !send_act->isChecked());
    if (send_act->isChecked() && header()->sectionSize(send_act->data().toInt()) < 10) {
        //header()->resizeSection(send_act->data().toInt(), MESSAGES_VIEW_DEFAULT_COL);
    }
    Q_UNUSED(toggle)
}

QHeaderView* ModelColumnsMenu::header() {
    return qobject_cast<QHeaderView*>(parent());
}

void ModelColumnsMenu::keyPressEvent(QKeyEvent* event) {
    if (event->key() != Qt::Key::Key_Space) {
        Super::keyPressEvent(event);
    }
}

void ModelColumnsMenu::mousePressEvent(QMouseEvent* event) {
    auto* act = activeAction();
    if (act != nullptr) {
        act->toggle();
    }
    else {
        QMenu::mousePressEvent(event);
    }
}

void ModelColumnsMenu::mouseReleaseEvent(QMouseEvent* event) {
    Q_UNUSED(event)
}

} // namespace model
} // namespace qx
