#ifndef QX_OBJECTPROPERTYBROWSER_H
#define QX_OBJECTPROPERTYBROWSER_H

#include "../src/libqxwidgets_global.h"
#include <QMap>
#include <QWidget>

QT_BEGIN_NAMESPACE
class QToolBar;
QT_END_NAMESPACE
class QtProperty;
class QtVariantProperty;
class QtAbstractPropertyBrowser;
class QtVariantPropertyManager;

namespace qx {

class LIBQXWIDGETS_EXPORT ObjectPropertyBrowser : public QWidget
{
	Q_OBJECT
	using Super = QWidget;
public:
	using UpdateFnc = std::function<void(QObject* o, int prop_idx, const QVariant& val)>;

	ObjectPropertyBrowser(QWidget *parent = 0);
	~ObjectPropertyBrowser();

	void setObject(QObject *object);
	QObject *object() const;
	void setUpdateFnc(UpdateFnc fnc) {m_updateFnc=fnc;}
	void onAddProperty();

	static ObjectPropertyBrowser* instance();
	Q_SLOT void updateValues();
protected:
	QtVariantProperty* propertyFromMetaProperty(const QMetaProperty& mprop, const QVariant& val);
	void onObjectDestroyed();
	void addClassProperties(const QMetaObject *metaObject);
	void updateClassProperties(const QMetaObject *metaObject, bool recursive);
	void saveExpandedState();
	void restoreExpandedState();
	void onValueChanged(QtProperty *property, const QVariant &value);

	QObject                  *m_object;
	UpdateFnc m_updateFnc;
	bool m_enableUpdate = false;

	QMap<const QMetaObject *, QtProperty *> m_classToProperty;
	QMap<QtProperty *, const QMetaObject *> m_propertyToClass;
	//QMap<QtProperty *, int>     m_propertyToIndex;
	QMap<const QMetaObject *, QMap<int, QtVariantProperty *> > m_classToIndexToProperty;
	QMap<QtProperty *, bool>    m_propertyToExpanded;
	QList<QtProperty *>         m_topLevelProperties;
	QtAbstractPropertyBrowser    *m_browser;
	QtVariantPropertyManager *m_manager;
	QtVariantPropertyManager *m_readOnlyManager;
private:
	QToolBar* m_tb = nullptr;
};

} // namespace qx

#endif // QX_OBJECTPROPERTYBROWSER_H
