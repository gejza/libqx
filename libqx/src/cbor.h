#ifndef QX_CBOR_H
#define QX_CBOR_H

#include "libqx_global.h"

#include <QCborStreamWriter>
#include <QCborStreamReader>

namespace qx {

class LIBQX_EXPORT CborWriter : public QCborStreamWriter
{
	using Super = QCborStreamWriter;
public:
	CborWriter();
	QByteArray data() const {return _d;}
private:
	QByteArray _d;
};

class LIBQX_EXPORT CborReader : public QCborStreamReader
{
    using Super = QCborStreamReader;
public:
    QString decodeString();
    QByteArray decodeByteArray();
};

QString LIBQX_EXPORT dumpCbor(const QByteArray& data);

} // namespace qx

#endif // QX_CBOR_H
