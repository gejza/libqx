#include "dobject.h"

#include <QDataStream>
#include <QMap>
#include <QVariant>
#include <QDebug>

namespace qx {

class DObjectData : public QSharedData
{
public:
	QMap<QString, QVariant> vals;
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

void DObject::setProperty(const QString &name, const QVariant &val)
{
	m_d->vals.insert(name, val);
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
	out << m_d->vals;
}


void DObject::unpack(QDataStream &in)
{
	quint8 magic;
	in >> magic;
	if (magic != 1) {
		return;
	}
	in >> m_d->vals;
}

void DObject::dump()
{
	for (auto it=m_d->vals.begin();it != m_d->vals.end();++it) {
		qInfo() << it.key() << "=" << it.value();
	}
}

DObject DObject::unpack(const QByteArray &data)
{
	QDataStream in(data);
	DObject ret;
	in >> ret;
	return ret;
}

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
