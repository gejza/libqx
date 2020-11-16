#ifndef QX_IO_STDSTREAM_H
#define QX_IO_STDSTREAM_H

#include "iostream.h"
#include "../log.h"

namespace qx {
namespace io {

/*
class LIBQX_EXPORT StdStream : public IOStream //, public LogOutput
{
	//Q_INTERFACES(qx::LogOutput)
	using Super = IOStream;
public:
	explicit StdStream(QObject *parent = nullptr);
	~StdStream() override;

	qint64 writeData(const char *data, qint64 len) override;
	bool atEnd() const override;

};
*/

} // namespace io
} // namespace qx

#endif // QX_IO_STDSTREAM_H
