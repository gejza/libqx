#ifndef QX_IO_PRINTOUT_H
#define QX_IO_PRINTOUT_H

#include "../libqx_global.h"
#include "lineblock.h"
#include <QString>
#include <Qt>

namespace qx {
namespace io {

class LineBlock;

class LIBQX_EXPORT PrintOut
{
public:
	enum class Channel
	{
		StdOut,
		StdLog,
		Interactive,
	};

	PrintOut(int fileno);
	~PrintOut();

	static PrintOut& global();

	bool hasColors(Channel ch) const;
	void writeToStdOut(Channel ch, const QString& str);
	void writeToStdOut(Channel ch, const char *data, qint64 len = -1);
	void writeToStdOutLn(Channel ch, const QString& str);
	void writeToStdOutLn(Channel ch, const LineBlock& lb);

	void writeLog(QtMsgType type, const QMessageLogContext &context, const QString &msg);

	void setStatusLine(const LineBlock& lb);
	void writePrompt2(const QString& str, int cursor);
	void writeProgress(const QString& label, qint64 val, qint64 max);
	void writeProgressSize(const QString& label, qint64 val, qint64 max, qint64 alred);
	Q_DECL_DEPRECATED bool isPrompted() const {return _prompted;}

	//void setColor(Qt::GlobalColor c);
	//void resetColor();
	void setProgress(const LineBlockPtr<LineBlockData>& lb);

	void hidePrompt();
	void finishPrompt();

	int terminalWidth(Channel ch);
protected:
	void write_stdout(const char *data, qint64 len = -1);
private:
	int _fileno_stdout = 1;
	int _fileno_stderr = 2;
	bool __colored = false;
	bool _prompted = false;
	//uint __progressHash = 0;
	QString _prom;
	LineBlock _statLine;
	LineBlockPtr<LineBlockData> _progress;
};

} // namespace io
} // namespace qx

#endif // QX_IO_PRINTOUT_H
