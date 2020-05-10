#ifndef QX_OBJECTPROPERTYBROWSER_H
#define QX_OBJECTPROPERTYBROWSER_H

#include "libqxwidgets_global.h"
#include <QWidget>

QT_BEGIN_NAMESPACE
class QToolBar;
QT_END_NAMESPACE

namespace qx {

class ObjectPropertyBrowserPrivate;

class LIBQXWIDGETS_EXPORT ObjectPropertyBrowser : public QWidget
{
	Q_OBJECT
	using Super = QWidget;
public:
	ObjectPropertyBrowser(QWidget *parent = 0);
	~ObjectPropertyBrowser();

	void setObject(QObject *object);
	QObject *object() const;
	void onAddProperty();

	static ObjectPropertyBrowser* instance();
	Q_SLOT void updateValues();
protected:
	void onObjectDestroyed();
private:
	QToolBar* m_tb = nullptr;
	ObjectPropertyBrowserPrivate *d_ptr;
	Q_DECLARE_PRIVATE(ObjectPropertyBrowser)
	Q_DISABLE_COPY(ObjectPropertyBrowser)
	Q_PRIVATE_SLOT(d_func(), void slotValueChanged(QtProperty *, const QVariant &))
};

} // namespace qx

#endif // QX_OBJECTPROPERTYBROWSER_H
