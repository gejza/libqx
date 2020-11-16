#ifndef QX_IO_PRINTOUT_H
#define QX_IO_PRINTOUT_H

#include "../libqx_global.h"
#include <QString>
#include <Qt>

namespace qx {
namespace io {

class LIBQX_EXPORT PrintOut
{
public:
	PrintOut(int fileno);
	~PrintOut();

	static PrintOut& global();
private:
	//void writeToOut(char c);
	//void writeToOut(const QString& str);
	//void writeToOut(const char *data, qint64 len = -1);
public:
	void writeToStdOut(const QString& str);
	void writeToStdOut(const char *data, qint64 len = -1);
	void writeToStdOutLn(const QString& str);

	void writeLog(QtMsgType type, const QMessageLogContext &context, const QString &msg);

	void writePrompt2(const QString& str, int cursor);
	void writeProgress(const QString& label, qint64 val, qint64 max);
	void writeProgressSize(const QString& label, qint64 val, qint64 max, qint64 alred);
	Q_DECL_DEPRECATED bool isPrompted() const {return _prompted;}

	void setColor(Qt::GlobalColor c);
	void resetColor();

	void hidePrompt();
	void finishPrompt();

	int terminalWidth();
protected:
	void write_stdout(const char *data, qint64 len = -1);
private:
	int _fileno_stdout = 1;
	int _fileno_stderr = 2;
	bool __colored = false;
	bool _prompted = false;
	//uint __progressHash = 0;
	QString _prom;
};

} // namespace io
} // namespace qx

#endif // QX_IO_PRINTOUT_H
