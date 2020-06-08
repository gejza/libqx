#ifndef QX_UI_INFOBAR_H
#define QX_UI_INFOBAR_H

#include "../libqxwidgets_global.h"

#include <QFrame>

class QLabel;

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT InfoBar : public QFrame
{
	Q_OBJECT
	using Super = QFrame;
public:
	explicit InfoBar(QWidget *parent = nullptr);
	~InfoBar() override;
	void setIcon(const QIcon& icon);
	void setText(const QString& text);

	Q_SIGNAL void closeRequest();
private:
	QLabel *infoWidgetIcon = nullptr;
	QLabel *infoWidgetLabel = nullptr;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_INFOBAR_H
