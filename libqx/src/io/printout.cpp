#include "lineblock.h"
#include "printout.h"
#include "printutils.h"
#include "../utils.h"
#include "../exception.h"
#include "../string/format.h"

#include <QByteArray>
#include <QString>
#include <QThread>
#include <qhash.h>

#include <unistd.h>
#include <string.h>
#ifdef Q_OS_UNIX
#include <sys/ioctl.h> //ioctl() and TIOCGWINSZ
#endif

namespace qx {
namespace io {

struct LogEntry
{
	QtMsgType type;
	qint64 ms = 0;
	SourceInfo src;
	const char *category = nullptr;
	QString msg;
};

TermStreamOutput::~TermStreamOutput()
{
	if (prompted) {
		hidePrompt();
	}
}

void TermStreamOutput::write(const char *data, qint64 len)
{
	if (prompted) {
		hidePrompt();
	}
	write_out(data, len);
	if (is_promp) {
		reprompt();
	}
}

void TermStreamOutput::write(const LineBlock &lb)
{
	QByteArray str = lb.toString(LineBlock::RenderFormat::AnsiEscape, width(), LineBlock::RenderOptions()).toUtf8();
	if (!str.endsWith('\n')) {
		str.append('\n');
	}
	write(str.data(), str.size());
}

void TermStreamOutput::setPrompt(const LineBlock &lb, int cur)
{
	is_promp = true;
	prompt = lb;
	cursor = cur;
	reprompt();
	//QThread::msleep(400);
}

int TermStreamOutput::width()
{
#ifdef Q_OS_UNIX
	struct winsize size;
	size.ws_col = 120;
	::ioctl(fileno, TIOCGWINSZ, &size);
	return size.ws_col;
#else
    return 80;
#endif
}

void TermStreamOutput::clearPrompt()
{
	hidePrompt();
	is_promp = false;
}

void TermStreamOutput::hidePrompt()
{
	if (!prompted) {
		return;
	}
	write_out("\033[0m\r\033[K");
	prompted = false;
}

void TermStreamOutput::finishPrompt()
{
	if (!prompted) {
		return;
	}
	write_out("\033[0m\n");
	prompted = false;
	is_promp = false;
}

void TermStreamOutput::write_out(const char *data, qint64 len)
{
	if (fileno < 0) {
		return;
	}
	if (len < 0) {
		len = ::strlen(data);
	}
	::write(fileno, data, len);
}

void TermStreamOutput::show_prompt(const QString &str, int cursor)
{
	if (prompted) {
		write_out("\r\033[K");
	}
	write_out(str.toUtf8());
	if (cursor >= 0) {
		write_out("\033[");
		write_out(QString::number(cursor).toLatin1().data());
		write_out("G");
	}
	prompted = true;
}

void TermStreamOutput::reprompt()
{
	if (!is_promp) {
		return;
	}
	show_prompt(prompt.toString(LineBlock::RenderFormat::AnsiEscape, width(), LineBlock::RenderOptions()), cursor);
}

PrintOut::PrintOut()
{
	if (::isatty(STDOUT_FILENO) && ::isatty(STDERR_FILENO)) {
		_term.fileno = STDOUT_FILENO;
		_term_stdout = true;
		_term_log = true;
	}
	else if (::isatty(STDOUT_FILENO)) {
		_term.fileno = STDOUT_FILENO;
		_term_stdout = true;
	}
	else if (::isatty(STDERR_FILENO)) {
		_term.fileno = STDERR_FILENO;
		_term_log = true;
	}
}

PrintOut::~PrintOut()
{

}

PrintOut &PrintOut::global()
{
	static PrintOut po;
	return po;
}

bool PrintOut::hasColors(PrintOut::Channel ch) const
{
	switch (ch) {
	case Channel::StdOut:
		return _term_stdout;
	case Channel::StdLog:
		return _term_log;
	case Channel::Interactive:
		return true;
	default:
		return false;
	}
}

void PrintOut::write_stdout(const char *data, qint64 len)
{
	if (len < 0) {
		len = ::strlen(data);
	}
	::write(STDOUT_FILENO, data, len);
}

void PrintOut::write_stderr(const char *data, qint64 len)
{
	if (len < 0) {
		len = ::strlen(data);
	}
	::write(STDERR_FILENO, data, len);
}

//void PrintOut::writeToOut(char c)
//{
//	writeToOut(&c, 1);
//}

//void PrintOut::writeToOut(const QString &str)
//{
//	QByteArray d = str.toUtf8();
//	writeToOut(d.data(), d.size());
//}

//void PrintOut::writeToOut(const char *data, qint64 len)
//{
//	if (_prompted) {
//		hidePrompt();
//	}
//	write_stdout(data, len);
//}

void PrintOut::writeToOut(Channel ch, const QString &str)
{
	QByteArray d = str.toUtf8();
	writeToOut(ch, d.data(), d.size());
}

void PrintOut::writeToOut(Channel ch, const char *data, qint64 len)
{
	if (ch == Channel::StdLog) {
		if (!_term_log) {
			write_stderr(data, len);
			return;
		}
	}
	if (ch == Channel::StdOut) {
		if (!_term_stdout) {
			write_stdout(data, len);
			return;
		}
	}
	_term.write(data, len);
}

void PrintOut::writeToOutLn(Channel ch, const QString &str)
{
	writeToOut(ch, str+'\n');
}

void PrintOut::writeToOutLn(PrintOut::Channel ch, const LineBlock &lb)
{
	writeToOutLn(ch, lb.toString(hasColors(ch) ? LineBlock::RenderFormat::AnsiEscape:LineBlock::RenderFormat::Plain, 200, LineBlock::RenderOptions()));
}

void PrintOut::writeLog(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	if (_term_log) {
		LineBlockList lb = necrolog2(type, context, msg);
		_term.write(lb);
	}
	else {
		LineBlockList lb = necrolog2(type, context, msg);
		writeToOutLn(Channel::StdLog, lb.toString(LineBlock::RenderFormat::Plain, -1, LineBlock::RenderOptions()));
	}
}

void PrintOut::writeOutput(const QString &msg)
{
	writeToOut(Channel::StdOut, msg);
}

void PrintOut::setStatusLine(const LineBlock &lb)
{
	_term.setPrompt(lb);
}

void PrintOut::writePrompt(const LineBlock &lb, int cursor)
{
	_term.setPrompt(lb, cursor);
}

void PrintOut::writeProgress(const QString &label, qint64 val, qint64 max)
{
	if (!_term) {
		return;
	}
	qx::io::LineBlockList bl;
	auto l = bl.addList();
	l.setBackgroundColor(Qt::green).setMargin(2);
	l.addString(label);
	//l->addString(QString("[%1/%2]").arg(proc, 4))->_margin = 2;
	l.addString(QString("[%1/%2]").arg(val).arg(max)).setMargin(2);
	if (max > 0) {
		bl.addProgress(val,max, 0).setMargin(1);
	}
	_term.setPrompt(bl);
}

void PrintOut::writeProgressSize(const QString &label, qint64 val, qint64 max, qint64 alred)
{
	LineBlockList bl;
	auto l = bl.addList();
	l.setBackgroundColor(Qt::green).setMargin(2);
	l.addString(label);
	//l->addString(QString("[%1/%2]").arg(proc, 4))->_margin = 2;
    l.addString(QString("[%1/%2]").arg(string::fileSizeToString(val)).arg(string::fileSizeToString(max))).setMargin(2);
	if (max > 0) {
		bl.addProgress(val,max, alred).setMargin(1);
	}
	_term.setPrompt(bl);
}

void PrintOut::setProgress(const LineBlockPtr<LineBlockData> &lb)
{
	_progress = lb;
}

void PrintOut::clearPrompt()
{
	_term.clearPrompt();
}

void PrintOut::finishPrompt()
{
	_term.finishPrompt();
}

int PrintOut::terminalWidth(Channel ch)
{
	if (!hasColors(ch)) {
		return 1000;
	}
	return _term.width();
}

} // namespace io
} // namespace qx
