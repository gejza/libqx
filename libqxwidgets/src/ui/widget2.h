#ifndef QX_UI_WIDGET2_H
#define QX_UI_WIDGET2_H

#include "../libqxwidgets_global.h"

#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QSettings)

class QVBoxLayout;
class QToolBar;

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT Widget2 : public QWidget
{
	Q_OBJECT
	using Super = QWidget;
public:
	explicit Widget2(QWidget *parent = nullptr);
    void addMessage(const QString& msg, const QIcon& icon);
    QToolBar* toolBar();
    virtual void readSettings(QSettings &settings);
    virtual void writeSettings(QSettings &settings);
protected:

	QToolBar* _tb = nullptr;
	QVBoxLayout *layout = nullptr;
	int _infoPos = 0;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_WIDGET2_H
