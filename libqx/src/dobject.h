#ifndef QX_DOBJECT_H
#define QX_DOBJECT_H

#include "libqx_global.h"

#include <QSharedDataPointer>
class QVariant;

namespace qx {

class DObjectData;

class LIBQX_EXPORT DObject
{
public:
	DObject();
	DObject(const DObject &);
	DObject &operator=(const DObject &);
	~DObject();

	void setProperty(const QString& name, const QVariant& val);

	QByteArray pack() const;
	void pack(QDataStream &out) const;

	static DObject unpack(const QByteArray& data);
	void unpack(QDataStream& in);

	void dump();
private:
	QSharedDataPointer<DObjectData> m_d;
};

} // namespace qx

LIBQX_EXPORT QDataStream &operator<<(QDataStream &out, const qx::DObject &o);
LIBQX_EXPORT QDataStream &operator>>(QDataStream &in, qx::DObject &o);

#endif // QX_DOBJECT_H
