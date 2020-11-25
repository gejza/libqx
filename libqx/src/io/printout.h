#ifndef QX_IO_PRINTOUT_H
#define QX_IO_PRINTOUT_H

#include "../libqx_global.h"
#include "lineblock.h"
#include <QString>
#include <Qt>

namespace qx {
namespace io {

class LineBlock;

class TermStreamOutput
{
public:
	~TermStreamOutput();

	int fileno = -1;
	bool prompted = false;
	int cursor = -1;
	bool is_promp = false;

	void write(const char *data, qint64 len = -1);
	void write(const LineBlock& lb);
	void setPrompt(const LineBlock& lb, int cur = -1);
	//void setPrompt(const QString& msg, int cur = -1);
	int width();
	void clearPrompt();
	void finishPrompt();

	operator bool() const {
		return fileno >= 0;
	}
private:
	LineBlock prompt;
protected:
	void hidePrompt();
	void write_out(const char *data, qint64 len = -1);
	void show_prompt(const QString &str, int cursor = -1);
	void reprompt();
};

class LIBQX_EXPORT PrintOut
{
public:
	enum class Channel
	{
		StdOut,
		StdLog,
		Interactive,
	};

	PrintOut();
	~PrintOut();

	static PrintOut& global();

	bool hasColors(Channel ch) const;
	void writeToOut(Channel ch, const QString& str);
	void writeToOut(Channel ch, const char *data, qint64 len = -1);
	void writeToOutLn(Channel ch, const QString& str);
	void writeToOutLn(Channel ch, const LineBlock& lb);

	void writeLog(QtMsgType type, const QMessageLogContext &context, const QString &msg);
	void writeOutput(const QString &msg);

	void setStatusLine(const LineBlock& lb);
	void writePrompt(const LineBlock& lb, int cursor);
	void writeProgress(const QString& label, qint64 val, qint64 max);
	void writeProgressSize(const QString& label, qint64 val, qint64 max, qint64 alred);
	//Q_DECL_DEPRECATED bool isPrompted() const {return _term.prompted;}

	//void setColor(Qt::GlobalColor c);
	//void resetColor();
	void setProgress(const LineBlockPtr<LineBlockData>& lb);

	void clearPrompt();
	void finishPrompt();

	int terminalWidth(Channel ch);
protected:
	void write_stdout(const char *data, qint64 len = -1);
	void write_stderr(const char *data, qint64 len = -1);
private:
	TermStreamOutput _term;
	bool _term_stdout = false;
	bool _term_log = false;


	//uint __progressHash = 0;
	QString _prom;
	LineBlock _statLine;
	LineBlockPtr<LineBlockData> _progress;
};

} // namespace io
} // namespace qx

#endif // QX_IO_PRINTOUT_H
