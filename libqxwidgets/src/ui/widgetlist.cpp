#include "widgetlist.h"

#include <qx/assert.h>

#include <QLayout>

namespace qx {
namespace ui {

QX_CATEGORY("qx.widget.widgetlist");

WidgetList::WidgetList(QWidget *parent)
    : Super{parent}
{
    
}

void WidgetList::clear()
{
    for (auto *w : list) {
        layout()->removeWidget(w);
        if (w->parentWidget() == this) {
            w->deleteLater();
        }
    }
    list.clear();
}

void WidgetList::addWidget(QWidget *w)
{
    QX_ASSERT2(layout());
    QX_ASSERT_R(!list.contains(w), return);
    //QX_ASSERT2(w->parentWidget(), this);
    //w->setParent(this);
    layout()->addWidget(w);
    list.append(w);
}

} // namespace ui
} // namespace qx
