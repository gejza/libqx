#ifndef QX_UI_WIDGETLIST_H
#define QX_UI_WIDGETLIST_H

#include <QWidget>
#include "../libqxwidgets_global.h"

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT WidgetList : public QWidget
{
    Q_OBJECT
    using Super = QWidget;

public:
    explicit WidgetList(QWidget *parent = nullptr);
    void clear();
    void addWidget(QWidget *w);

protected:
    QList<QWidget *> list;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_WIDGETLIST_H
