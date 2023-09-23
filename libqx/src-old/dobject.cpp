#include "dobject.h"

#include <QDataStream>
#include <QMap>
#include <QVariant>
#include <QDebug>
#include <QDateTime>
#include <QIODevice>

namespace qx {

class DObjectData : public QSharedData
{
public:
	QMap<int, QVariant> nvals;
	QMap<QString, QVariant> svals;
};

DObject::DObject() : m_d(new DObjectData)
{

}

DObject::DObject(const DObject &rhs) : m_d(rhs.m_d)
{

}

DObject &DObject::operator=(const DObject &rhs)
{
	if (this != &rhs)
		m_d.operator=(rhs.m_d);
	return *this;
}

DObject::~DObject()
{

}

QMap<int, QVariant> DObject::allProps() const
{
	return m_d->nvals;
}

QList<int> DObject::propIds() const
{
	return m_d->nvals.keys();
}

QVariant DObject::prop(int pid, const QVariant &def) const
{
	return m_d->nvals.value(pid, def);
}

QVariant DObject::prop(const QString &name, const QVariant &def) const
{
	return m_d->svals.value(name, def);
}

bool DObject::hasProp(int pid) const
{
	return m_d->nvals.contains(pid);
}

bool DObject::removeProp(int pid)
{
	if (m_d->nvals.contains(pid)) {
		m_d->nvals.remove(pid);
		return true;
	}
	return false;
}

bool DObject::setProperty(int pid, const QVariant &val)
{
	if (val.isNull() || (val.userType() == QVariant::String && val.toString().isEmpty())
		|| (val.userType() == QVariant::Int && val.toInt() == 0)) {
		return removeProp(pid);
	}
	if (m_d->nvals.value(pid) != val) {
		m_d->nvals.insert(pid, val);
		return true;
	}
	return false;
}

void DObject::setProperty(const QString &name, const QVariant &val)
{
	m_d->svals.insert(name, val);
}

QByteArray DObject::pack() const
{
	QByteArray ret;
	QDataStream out(&ret, QIODevice::WriteOnly);
	out << *this;
	return ret;
}

void DObject::pack(QDataStream &out) const
{
	out << (quint8)1;
	out << m_d->nvals;
	out << m_d->svals;
}


void DObject::unpack(QDataStream &in)
{
	quint8 magic;
	in >> magic;
	if (magic != 1) {
		return;
	}
	in >> m_d->nvals;
	in >> m_d->svals;
}

void DObject::dump()
{
	for (auto it=m_d->nvals.begin();it != m_d->nvals.end();++it) {
		qInfo() << it.key() << "=" << it.value();
	}
	for (auto it=m_d->svals.begin();it != m_d->svals.end();++it) {
		qInfo() << it.key() << "=" << it.value();
	}
}

DObject DObject::unpack(const QByteArray &data)
{
	if (data.count() > 0 && data.at(0) == 1) {
		QDataStream in(data);
		DObject ret;
		in >> ret;
		return ret;
	}
	DObject ret;
	qx::format::Readed r(data);
	for (int i=0;r.propId(i);++i) {
		uint16_t pid = r.propId(i);
		ret.setProperty(pid, r.toVariant(i));
	}
	return ret;
}

namespace format {



QString format::Readed::toString(int idx) const
{
	return QString::fromUtf8(data.data()+toInt(idx));
}

QVariant Readed::toVariant(int idx) const
{
	if (dataId(idx)->type == WTDateTime) {
		return QDateTime::fromSecsSinceEpoch(toInt(idx));
	}
	if (dataId(idx)->type == WTString || dataId(idx)->type == QVariant::String) {
		return toString(idx);
	}
	if (dataId(idx)->type == WtIntList || dataId(idx)->type > 1000) {
		int num = toInt(idx) >> 16;
		const int* p = valueAt<int>(toInt(idx) & 0xffff);
		QList<int> ret;
		for (int i=0;i < num;++i) {
			ret << p[i];
		}
		return QVariant::fromValue(ret);
	}
	return toInt(idx);
}

QByteArray pack(const PropMap &m)
{
	int off = (m.size()+1) * sizeof(DataId);
	QByteArray data;
	QVector<DataId> aa;
	for (auto it=m.begin();it != m.end();++it) {
		DataId h{0,0,0};
		h.pid = it.key();
		if (it.value().userType() == qMetaTypeId<QList<int> >()) {
			h.type = WtIntList;
			QVector<int> vl = it.value().value<QList<int> >().toVector();
			h.data = (vl.count() << 16) | (off+data.size());
			data.append(reinterpret_cast<const char*>(vl.constData()), sizeof(int)*vl.count());
		}
		else if (it.value().userType() == QMetaType::QDateTime) {
			h.type = WTDateTime;
			h.data = it.value().toDateTime().toSecsSinceEpoch();
		}
		else if (it.value().userType() == QMetaType::QString) {
			h.type = WTString;
			h.data = off+data.size();
			data.append(it.value().toString().toUtf8());
			data.append((char)0x00);
		}
		else {
			h.type = WTInt;
			h.data = it.value().toInt();
		}
		aa.append(h);
	}
	aa.append(DataId{0,0,0});
	QByteArray ret;
	ret.append(reinterpret_cast<const char*>(aa.data()), off);
	ret.append(data);
	return ret;
}

} // namespace format

} // namespace qx

QDataStream &operator<<(QDataStream &out, const qx::DObject &o)
{
	o.pack(out);
	return out;
}

QDataStream &operator>>(QDataStream &in, qx::DObject &o)
{
	o.unpack(in);
	return in;
}
