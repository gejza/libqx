#include "utils.h"

#include <QJsonObject>
#include <QMetaObject>
#include <QString>
#include <QDebug>
#include <QMetaProperty>
#include <QTime>
#include <QLocale>
#include <QJsonDocument>
#include <QCborStreamWriter>
#include <QFile>
#include <QTimer>
#include <QFileInfo>
#include <QRect>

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

QString Utils::pathAbsolute(const QString &fp)
{
	QString ret = QFileInfo(fp).absoluteFilePath();
	while (ret.endsWith('/')) {
        ret.remove(ret.size()-1, 1);
	}
	return ret;
}

QString Utils::pathParent(const QString &p)
{
	int sep = p.lastIndexOf('/');
	if (sep < 0) {
		return QString(QLatin1Char('.'));
	}
	if (sep == 0) {
		 return QString(QLatin1Char('/'));
	}
	return p.left(sep);
}

QString Utils::pathFileName(const QString &p)
{
	int sep = p.lastIndexOf('/');
	if (sep < 0) {
		return p;
	}
	return p.mid(sep+1);
}

QString Utils::fileSizeToString(qint64 size)
{
#if QT_VERSION >= QT_VERSION_CHECK(5,10,0)
	return QLocale().formattedDataSize(size);
#else
	return QString::number(size);
#endif
}

QString Utils::nsecsToString(qint64 t)
{
	if (t < 1000) {
		return tr("%1ns").arg(t);
	}
	if (t < 10000) {
		return tr("%1us").arg(t / 1000.f);
	}
	t = t / 1000;
	if (t < 1000) {
		return tr("%1us").arg(t);
	}
	if (t < 10000) {
		return tr("%1ms").arg(t / 1000.f);
	}
	t = t / 1000;
	if (t < 1000) {
		return tr("%1ms").arg(t);
	}
	if (t < 10000) {
		return tr("%1s").arg(t / 1000.f);
	}
	QString ret;
	if (t > (24*60*60*1000)) {
		ret = tr("%1d ").arg(t / (24*60*60*1000));
		t = t % (24*60*60*1000);
	}
	ret += QTime::fromMSecsSinceStartOfDay(t).toString();
	return ret;
}

QString Utils::msecsToString(qint64 t)
{
	return nsecsToString(t * 1000000);
}

QString Utils::secsToString(qint64 t)
{
	return msecsToString(t * 1000);
}

QString Utils::timeToString(qint64 t, Utils::TimeUnit unit)
{
	switch (unit) {
	case TimeUnit::NanoSeconds:
		return nsecsToString(t);
	case TimeUnit::MiliSeconds:
		return msecsToString(t);
	case TimeUnit::Seconds:
		return secsToString(t);
	}
	QX_UNREACHABLE();
}

QString Utils::avgToString(int n, qint64 t, Utils::TimeUnit tu)
{
	if (!n) {
		return qsl("nan");
	}
	return timeToString(t / n, tu);
}

QString Utils::percentToString(qint64 v, qint64 tot)
{
	if (!tot) {
		return qsl("nan");
	}
	qint64 p = v * 100 / tot;
	if (p < 10) {
		return QString("%1%").arg(v * 100. / tot);
	}
	return QString("%1%").arg(p);
}

QString Utils::printable(const QByteArray &data)
{
	QString ret;
	//return QString::fromLatin1(data);
	for (auto it=data.begin();it != data.end();++it) {
		QChar c(*it);
		if (c.isPrint()) {
			ret.append(c);
		}
		else {
			unsigned int ii = *it;
			ret.append(QString("\\%1").arg(ii));
		}
	}
	return ret;
}

QByteArray Utils::fileContent(const QString &fn)
{
	QFile f(fn);
	if (!f.open(QIODevice::ReadOnly)) {
		qWarning() << "Failed open file" << fn;
		return QByteArray();
	}
    return f.readAll();
}

bool Utils::fileWriteContent(const QString &fn, const QByteArray &data)
{
    QFile f(fn);
    if (!f.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed open file" << fn;
        return false;
    }
    f.write(data);
    return true;
}

QStringList Utils::parseCsvLine(const QString &line, int lineno)
{
	QStringList ret;
	int pos = 0;
	while (pos < line.size()) {
		if (line.at(pos).isSpace()) {
			pos++;
			continue;
		}
		if (line.at(pos) == '\"') {
			int end = line.indexOf('\"', pos+1);
			if (end < 0) {
				qWarning() << "Unterminated string at" << lineno << pos;
				return ret;
			}
			ret << line.mid(pos+1, end-pos-1);
			pos = end+1;
		}
		else {
			int end = line.indexOf(',', pos);
			ret << line.mid(pos, end-pos).trimmed();
			if (end >= 0) {
				pos = end;
			}
			else {
				return ret;
			}
		}
		while (pos < line.size() && line.at(pos).isSpace()) {
			pos++;
		}
		if (pos == line.size()) {
			return ret;
		}
		int end = line.indexOf(',', pos);
		if (end < 0) {
			qWarning() << "Parse error at" << lineno << pos;
			return ret;
		}
		pos = end+1;
	}
	return ret;
}

QByteArray Utils::jsonToByteArray(const QJsonObject &json)
{
	QJsonDocument d(json);
    return d.toJson();
}

QByteArray Utils::jsonToByteArray(const QJsonArray &json)
{
    QJsonDocument d(json);
    return d.toJson();
}

QVariant toTypedVariant(QMetaType type, const QJsonValue& jv)
{
    switch (type.id()) {
    case QMetaType::Bool:
		return jv.toBool();
    case QMetaType::Int:
    case QMetaType::UInt:
    case QMetaType::LongLong:
    case QMetaType::ULongLong:
		return jv.toInt();
    case QMetaType::Double:
		return jv.toDouble();
    case QMetaType::QString:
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
        QVariant v = toTypedVariant(pm.metaType(), it.value());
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
        if (pm.isStored()) {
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

QJsonObject Utils::rectToJson(const QRect &rect)
{
    QJsonObject json;
    json["x"] = rect.x();
    json["y"] = rect.y();
    json["width"] = rect.width();
    json["hight"] = rect.height();
    return json;
}

QRect Utils::rectFromJson(const QJsonObject &json)
{
    return QRect(json["x"].toInt(), json["y"].toInt(), json["width"].toInt(), json["height"].toInt());
}

void Utils::writeCbor(QCborStreamWriter &writer, const QVariant &value)
{
	if (value.isNull()) {
		writer.appendNull();
		return;
	}
	switch (value.userType())
	{
    case QMetaType::QString:
		writer.append(value.toString());
		return;
    case QMetaType::Int:
		writer.append(value.toInt());
		return;
	}
	qWarning() << "Variant" << value << value.typeName() << "failed convert to cbor";
	writer.appendUndefined();
}

const RateCalc::Rate& RateCalc::addDiff(RateCalc::time t, RateCalc::num n)
{
	Rate ri;
	ri.t = t;
	ri.n = n;
	_sum += ri;
	if (_max_time > 0 && (ri.t+_curr.t) >= (_max_time / 200)) {
		_q.enqueue(_curr);
		_curr.t = 0;
		_curr.n = 0;
	}
	_curr += ri;
	while (_max_time > 0 && !_q.isEmpty() && _max_time < _sum.t) {
		_sum -= _q.dequeue();
	}
	return _sum;
}

void RateTimer::addNumbers(RateCalc::num n)
{
	_rate.addDiff(_timer.makeStep(), n);
}

void DelayTimer::activate(int msecs)
{
	if (_planned) {
		if (_timer.hasExpired()) {
			emit activated();
			_timer.setRemainingTime(msecs);
		}
	}
	else {
		_timer.setRemainingTime(msecs);
		QTimer::singleShot(msecs, this, &DelayTimer::onTimeout);
		_planned = true;
		return;
	}
}

void DelayTimer::onTimeout()
{
	Q_ASSERT(_planned);
	if (_timer.remainingTime() > 5) {
		QTimer::singleShot(_timer.remainingTime(), this, &DelayTimer::onTimeout);
		return;
	}
	_planned = false;
	emit activated();
}

CheckTimer::CheckTimer(int nsec)
	: _nsec(nsec)
{
	_timer.start();
}

CheckTimer::~CheckTimer()
{
	if (_timer.hasExpired(_nsec)) {
	}
}

} // namespace qx
