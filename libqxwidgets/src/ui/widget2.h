#ifndef QX_UI_WIDGET2_H
#define QX_UI_WIDGET2_H

#include "../libqxwidgets_global.h"
#include <qx/assert.h>
#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QSettings)

class QVBoxLayout;
class QToolBar;

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT Widget2 : public QWidget
{
	Q_OBJECT
    QX_CLASS_CATEGORY
	using Super = QWidget;
public:
    enum Flag {
        NoFlags = 0x0,
        ToolbarBottom = 0x1 << 0,
    };
    Q_DECLARE_FLAGS(Flags, Flag)

    explicit Widget2(QWidget *parent = nullptr, Flags flags = Flags());
    void addMessage(const QString& msg, const QIcon& icon);
    QToolBar* toolBar();
    void setWidget(QWidget* w);
    void setContentLayout(QLayout* contentLayout);
    virtual void readSettings(QSettings &settings);
    virtual void writeSettings(QSettings &settings);
protected:
    void updateLayout();
    Flags _flags;
	QToolBar* _tb = nullptr;
    int _infoPos = 0;
    QWidget* _widget = nullptr;
private:
    QVBoxLayout *layout = nullptr;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_WIDGET2_H
