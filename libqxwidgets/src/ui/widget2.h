#ifndef QX_UI_WIDGET2_H
#define QX_UI_WIDGET2_H

#include "../libqxwidgets_global.h"

#include <QWidget>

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
protected:
	QToolBar* toolBar();

	QToolBar* _tb = nullptr;
	QVBoxLayout *layout = nullptr;
	int _infoPos = 0;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_WIDGET2_H
