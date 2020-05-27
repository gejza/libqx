#include "utils.h"

#include <QJsonObject>
#include <QMetaObject>
#include <QString>
#include <QDebug>
#include <QMetaProperty>

namespace qx {

QString Utils::objectName(QObject *obj)
{
	if (!obj->objectName().isEmpty()) {
		return QString("%1(0x%2,%3)").arg(obj->metaObject()->className()).arg((qintptr)obj, 0, 16).arg(obj->objectName());
	}
	else {
		return QString("%1(%2)").arg(obj->metaObject()->className()).arg((qintptr)obj, 0, 16);
	}
}

QString Utils::classNameString(const char *clsname)
{
	QString ret = QLatin1String(clsname);
	int l = ret.lastIndexOf("::");
	if (l >= 0) {
		return ret.mid(l+2);
	}
	return ret;
}

QString Utils::classNameString(const QMetaObject *mo)
{
	if (mo) {
		return classNameString(mo->className());
	}
	return QStringLiteral("null");
}

QString Utils::fileSizeToString(qint64 size)
{
	int unit = 0;
	const char *units [] = {"B", "kB", "MB", "GB"};
	while (unit<3 && size>1023) {
		unit++;
		size /= 1024;
	}
	return QString("%1 %2").arg(size).arg(units[unit]);
}

QVariant toTypedVariant(QVariant::Type type, const QJsonValue& jv)
{
	switch (type) {
	case QVariant::Bool:
		return jv.toBool();
	case QVariant::Int:
	case QVariant::UInt:
	case QVariant::LongLong:
	case QVariant::ULongLong:
		return jv.toInt();
	case QVariant::Double:
		return jv.toDouble();
	case QVariant::String:
		return jv.toString();
	default:
		qWarning() << "Convert" << jv << "to default" << type;
		return jv.toVariant();
	};
}

void Utils::loadJsonToObject(QObject *o, const QJsonObject &json)
{
	for (auto it = json.constBegin();it != json.constEnd();++it) {
		QByteArray pn = it.key().toLatin1();
		int ip = o->metaObject()->indexOfProperty(pn.data());
		if (ip < 0) {
			qWarning() << "Property" << pn << "not found in" << o;
			continue;
		}
		QMetaProperty pm = o->metaObject()->property(ip);
		if (!pm.isWritable()) {
			qWarning() << "Set not writable property" << pn << "on" << o;
			continue;
		}
		qInfo() << "Writing" << pm.typeName() << pm.name() << it.value();
		QVariant v = toTypedVariant(pm.type(), it.value());
		if (!pm.write(o, v)) {
			qWarning() << "Failed set property" << pm.name() << "to" << v;
		}
	}
}

void Utils::saveJsonFromObject(QJsonObject &json, const QObject *o)
{
	json["typeName"] = o->metaObject()->className();
	for (int pn=0;pn < o->metaObject()->propertyCount();++pn) {
		QMetaProperty pm = o->metaObject()->property(pn);
		if (pm.isStored(o)) {
			json[pm.name()] = pm.read(o).toJsonValue();
		}
	}
}

QJsonObject Utils::saveJsonFromObject(const QObject *o)
{
	QJsonObject json;
	saveJsonFromObject(json, o);
	return json;
}

} // namespace qx
