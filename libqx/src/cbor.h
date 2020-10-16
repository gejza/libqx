#ifndef QX_CBOR_H
#define QX_CBOR_H

#include "libqx_global.h"

#include <QCborStreamWriter>

namespace qx {

class LIBQX_EXPORT CborWriter : public QCborStreamWriter
{
	using Super = QCborStreamWriter;
public:
	CborWriter(QByteArray *data);
};

QString LIBQX_EXPORT dumpCbor(const QByteArray& data);

} // namespace qx

#endif // QX_CBOR_H
