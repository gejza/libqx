#ifndef QX_IO_STDSTREAM_H
#define QX_IO_STDSTREAM_H

#include "iostream.h"
#include "../log.h"

namespace qx {
namespace io {

class LIBQX_EXPORT StdStream : public IOStream, public LogOutput
{
	Q_INTERFACES(qx::LogOutput)
	using Super = IOStream;
public:
	explicit StdStream(QObject *parent = nullptr);
	~StdStream() override;

	qint64 writeData(const char *data, qint64 len) override;
	bool atEnd() const override;

	void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;

	//void writePrompt2(const QString& str);
	void hidePrompt();
	void finishPrompt();
	bool isPrompted() const;

	void writeProgress(const QString& label, int val, int max);

	void setColor(Qt::GlobalColor c) override;
	void resetColor() override;


};

} // namespace io
} // namespace qx

#endif // QX_IO_STDSTREAM_H
