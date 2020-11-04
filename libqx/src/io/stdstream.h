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

	// log output
	static void necrolog(QIODevice* out, QtMsgType type, const QMessageLogContext &context, const QString &msg);

	void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;

	void writePrompt(const QString& str);
	void hidePrompt();
	void finishPrompt();
	bool isPrompted() const;

	void writeProgress(const QString& label, int proc);

	void setColor(Qt::GlobalColor c) override;
	void resetColor() override;

	static void writeToOut(char c);
	static void writeToOut(const QString& str);
	static void writeToOut(const char *data, qint64 len = -1);
};

} // namespace io
} // namespace qx

#endif // QX_IO_STDSTREAM_H
