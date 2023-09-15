#include "objectpropertybrowser.h"

#include <qx/utils.h>

#include "qtpropertybrowser/qtvariantproperty.h"
#include "qtpropertybrowser/qttreepropertybrowser.h"

#include <QtCore/QMetaObject>
#include <QtCore/QMetaProperty>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QToolBar>
#include <QDebug>

namespace qx {
namespace  {
int enumToInt(const QMetaEnum &metaEnum, int enumValue)
{
	QMap<int, int> valueMap; // dont show multiple enum values which have the same values
	int pos = 0;
	for (int i = 0; i < metaEnum.keyCount(); i++) {
		int value = metaEnum.value(i);
		if (!valueMap.contains(value)) {
			if (value == enumValue)
				return pos;
			valueMap[value] = pos++;
		}
	}
	return -1;
}

int intToEnum(const QMetaEnum &metaEnum, int intValue)
{
	QMap<int, bool> valueMap; // dont show multiple enum values which have the same values
	QList<int> values;
	for (int i = 0; i < metaEnum.keyCount(); i++) {
		int value = metaEnum.value(i);
		if (!valueMap.contains(value)) {
			valueMap[value] = true;
			values.append(value);
		}
	}
	if (intValue >= values.count())
		return -1;
	return values.at(intValue);
}

bool isSubValue(int value, int subValue)
{
	if (value == subValue)
		return true;
	int i = 0;
	while (subValue) {
		if (!(value & (1 << i))) {
			if (subValue & 1)
				return false;
		}
		i++;
		subValue = subValue >> 1;
	}
	return true;
}

bool isPowerOf2(int value)
{
	while (value) {
		if (value & 1) {
			return value == 1;
		}
		value = value >> 1;
	}
	return false;
}

int flagToInt(const QMetaEnum &metaEnum, int flagValue)
{
	if (!flagValue)
		return 0;
	int intValue = 0;
	QMap<int, int> valueMap; // dont show multiple enum values which have the same values
	int pos = 0;
	for (int i = 0; i < metaEnum.keyCount(); i++) {
		int value = metaEnum.value(i);
		if (!valueMap.contains(value) && isPowerOf2(value)) {
			if (isSubValue(flagValue, value))
				intValue |= (1 << pos);
			valueMap[value] = pos++;
		}
	}
	return intValue;
}

int intToFlag(const QMetaEnum &metaEnum, int intValue)
{
	QMap<int, bool> valueMap; // dont show multiple enum values which have the same values
	QList<int> values;
	for (int i = 0; i < metaEnum.keyCount(); i++) {
		int value = metaEnum.value(i);
		if (!valueMap.contains(value) && isPowerOf2(value)) {
			valueMap[value] = true;
			values.append(value);
		}
	}
	int flagValue = 0;
	int temp = intValue;
	int i = 0;
	while (temp) {
		if (i >= values.count())
			return -1;
		if (temp & 1)
			flagValue |= values.at(i);
		i++;
		temp = temp >> 1;
	}
	return flagValue;
}

QVariant propValue(const QMetaProperty& prop, const QVariant& val)
{
	if (prop.isEnumType()) {
		if (prop.isFlagType())
			return intToFlag(prop.enumerator(), val.toInt());
		else
			return intToEnum(prop.enumerator(), val.toInt());
	} else {
		return val;
	}
}
}

///////////////////

static ObjectPropertyBrowser* __instance = nullptr;

ObjectPropertyBrowser::ObjectPropertyBrowser(QWidget *parent)
	: QWidget(parent)
{
	__instance = this;
	m_object = 0;

	setObjectName("PropertyBrowser");
	setWindowTitle(tr("Properties"));
/*	m_tb = new  QToolBar(this);
	m_tb->setMovable(true);
	m_tb->setAllowedAreas(Qt::AllToolBarAreas);
	QAction *act = m_tb->addAction(QIcon::fromTheme("add-circle-outline"), tr("Add..."));
	connect(m_tb, &QToolBar::actionTriggered, this, &ObjectPropertyBrowser::onAddProperty);

	QScrollArea *scroll = new QScrollArea(this);
	scroll->setWidgetResizable(true);

	m_browser = new QtGroupBoxPropertyBrowser(this);
	QVBoxLayout *layout = new QVBoxLayout(this);
	layout->setMargin(0);
	layout->addWidget(scroll);
	scroll->setWidget(m_browser);*/

	QtTreePropertyBrowser *browser = new QtTreePropertyBrowser(this);
	browser->setRootIsDecorated(false);
	m_browser = browser;
	QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);
	layout->setSpacing(0);
	layout->addWidget(m_browser);
	//layout->addWidget(m_tb);

	m_readOnlyManager = new QtVariantPropertyManager(this);
	m_manager = new QtVariantPropertyManager(this);
	QtVariantEditorFactory *factory = new QtVariantEditorFactory(this);
	m_browser->setFactoryForManager(m_manager, factory);

	connect(m_manager, &QtVariantPropertyManager::valueChanged, this, &ObjectPropertyBrowser::onValueChanged);

}

ObjectPropertyBrowser::~ObjectPropertyBrowser()
{
}

void ObjectPropertyBrowser::setObject(QObject *object)
{
	if (m_object == object)
		return;
	m_enableUpdate = false;

	if (m_object) {
		disconnect(m_object, nullptr, this, nullptr);
		saveExpandedState();
		QListIterator<QtProperty *> it(m_topLevelProperties);
		while (it.hasNext()) {
			m_browser->removeProperty(it.next());
		}
		m_topLevelProperties.clear();
	}

	m_object = object;

	if (!m_object)
		return;

	addClassProperties(m_object->metaObject());

	restoreExpandedState();

	int mi = metaObject()->indexOfSlot(QMetaObject::normalizedSignature("updateValues()"));
	for (int idx = 0; idx < m_object->metaObject()->propertyCount(); idx++) {
		QMetaProperty metaProperty = m_object->metaObject()->property(idx);
		if (metaProperty.hasNotifySignal()) {
			connect(m_object, metaProperty.notifySignal(), this, metaObject()->method(mi));
		}
	}

	connect(object, &QObject::destroyed, this, &ObjectPropertyBrowser::onObjectDestroyed);
	m_enableUpdate = true;
}

QObject *ObjectPropertyBrowser::object() const
{
	return m_object;
}

void ObjectPropertyBrowser::onAddProperty()
{

}

#ifndef Q_OS_ANDROID
ObjectPropertyBrowser *ObjectPropertyBrowser::instance()
{
	return __instance;
}

void ObjectPropertyBrowser::updateValues()
{
	m_enableUpdate = false;
	if (object()) {
		updateClassProperties(object()->metaObject(), true);
	}
	m_enableUpdate = true;
}

QtVariantProperty *ObjectPropertyBrowser::propertyFromMetaProperty(const QMetaProperty &metaProperty, const QVariant &val)
{
	int type = metaProperty.userType();
	QtVariantProperty *subProperty = nullptr;
	if (!metaProperty.isReadable()) {
        subProperty = m_readOnlyManager->addProperty(QMetaType::QString, QLatin1String(metaProperty.name()));
		subProperty->setValue(QLatin1String("< Non Readable >"));
	} else if (metaProperty.isEnumType()) {
		if (metaProperty.isFlagType()) {
			subProperty = m_manager->addProperty(QtVariantPropertyManager::flagTypeId(), QLatin1String(metaProperty.name()));
			QMetaEnum metaEnum = metaProperty.enumerator();
			QMap<int, bool> valueMap;
			QStringList flagNames;
			for (int i = 0; i < metaEnum.keyCount(); i++) {
				int value = metaEnum.value(i);
				if (!valueMap.contains(value) && isPowerOf2(value)) {
					valueMap[value] = true;
					flagNames.append(QLatin1String(metaEnum.key(i)));
				}
			subProperty->setAttribute(QLatin1String("flagNames"), flagNames);
			subProperty->setValue(flagToInt(metaEnum, val.toInt()));
			}
		} else {
			subProperty = m_manager->addProperty(QtVariantPropertyManager::enumTypeId(), QLatin1String(metaProperty.name()));
			QMetaEnum metaEnum = metaProperty.enumerator();
			QMap<int, bool> valueMap; // dont show multiple enum values which have the same values
			QStringList enumNames;
			for (int i = 0; i < metaEnum.keyCount(); i++) {
				int value = metaEnum.value(i);
				if (!valueMap.contains(value)) {
					valueMap[value] = true;
					enumNames.append(QLatin1String(metaEnum.key(i)));
				}
			}
			subProperty->setAttribute(QLatin1String("enumNames"), enumNames);
			subProperty->setValue(enumToInt(metaEnum, val.toInt()));
		}
	} else if (m_manager->isPropertyTypeSupported(type)) {
		if (!metaProperty.isWritable())
			subProperty = m_readOnlyManager->addProperty(type, QLatin1String(metaProperty.name()) + QLatin1String(" (Non Writable)"));
		if (!metaProperty.isDesignable())
			subProperty = m_readOnlyManager->addProperty(type, QLatin1String(metaProperty.name()) + QLatin1String(" (Non Designable)"));
		else
			subProperty = m_manager->addProperty(type, QLatin1String(metaProperty.name()));
		subProperty->setValue(val);
	} else {
        subProperty = m_readOnlyManager->addProperty(QMetaType::QString, QLatin1String(metaProperty.name()));
		subProperty->setValue(QLatin1String("< Unknown Type >"));
		subProperty->setEnabled(false);
	}
	return subProperty;
}

void ObjectPropertyBrowser::onObjectDestroyed()
{
	if (!m_object)
		return;
	m_object = nullptr;
	saveExpandedState();
	QListIterator<QtProperty *> it(m_topLevelProperties);
	while (it.hasNext()) {
		m_browser->removeProperty(it.next());
	}
	m_topLevelProperties.clear();
}
#endif

void ObjectPropertyBrowser::updateClassProperties(const QMetaObject *metaObject, bool recursive)
{
	if (!metaObject)
		return;

	if (recursive)
		updateClassProperties(metaObject->superClass(), recursive);

	QtProperty *classProperty = m_classToProperty.value(metaObject);
	if (!classProperty)
		return;

	for (int idx = metaObject->propertyOffset(); idx < metaObject->propertyCount(); idx++) {
		QMetaProperty metaProperty = metaObject->property(idx);
		if (metaProperty.isReadable()) {
			if (m_classToIndexToProperty.contains(metaObject) && m_classToIndexToProperty[metaObject].contains(idx)) {
				QtVariantProperty *subProperty = m_classToIndexToProperty[metaObject][idx];
				if (metaProperty.isEnumType()) {
					if (metaProperty.isFlagType())
						subProperty->setValue(flagToInt(metaProperty.enumerator(), metaProperty.read(m_object).toInt()));
					else
						subProperty->setValue(enumToInt(metaProperty.enumerator(), metaProperty.read(m_object).toInt()));
				} else {
					subProperty->setValue(metaProperty.read(m_object));
				}
			}
		}
	}
}

void ObjectPropertyBrowser::addClassProperties(const QMetaObject *metaObject)
{
	if (!metaObject)
		return;

	//if (metaObject->propertyOffset() == 0) {
	//	return;
	//}
	addClassProperties(metaObject->superClass());

	QtProperty *classProperty = m_classToProperty.value(metaObject);
	if (!classProperty) {
		QString className = Utils::classNameString(metaObject);
		classProperty = m_manager->addProperty(QtVariantPropertyManager::groupTypeId(), className);
		m_classToProperty[metaObject] = classProperty;
		m_propertyToClass[classProperty] = metaObject;

		for (int idx = metaObject->propertyOffset(); idx < metaObject->propertyCount(); idx++) {
			QMetaProperty metaProperty = metaObject->property(idx);
			QtVariantProperty *subProperty = 0;
			subProperty = propertyFromMetaProperty(metaProperty, metaProperty.read(m_object));

			subProperty->setData(idx);
			classProperty->addSubProperty(subProperty);
			m_classToIndexToProperty[metaObject][idx] = subProperty;
		}
	} else {
		updateClassProperties(metaObject, false);
	}

	m_topLevelProperties.append(classProperty);
	m_browser->addProperty(classProperty);
}

void ObjectPropertyBrowser::saveExpandedState()
{

}

void ObjectPropertyBrowser::restoreExpandedState()
{

}



void ObjectPropertyBrowser::onValueChanged(QtProperty *property, const QVariant &value)
{
	if (!m_enableUpdate) {
		return;
	}
	if (!property->data().isValid()) {
		return;
	}
	m_enableUpdate = false;
	int idx = property->data().toInt();

	const QMetaObject *metaObject = m_object->metaObject();
	QMetaProperty metaProperty = metaObject->property(idx);
	if (m_updateFnc) {
		m_updateFnc(m_object, idx, propValue(metaProperty, value));
	}
	else {
		metaProperty.write(m_object, propValue(metaProperty, value));
	}
	updateClassProperties(metaObject, true);
	m_enableUpdate = true;
}


} // namespace qx

#include "moc_objectpropertybrowser.cpp"

