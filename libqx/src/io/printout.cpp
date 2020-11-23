#include "lineblock.h"
#include "printout.h"
#include "printutils.h"
#include "../utils.h"

#include <QByteArray>
#include <QString>
#include <qhash.h>

#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h> //ioctl() and TIOCGWINSZ

namespace qx {
namespace io {

PrintOut::PrintOut(int fileno)
	: _fileno_stdout(fileno)
{
	__colored = ::isatty(fileno) != 0;
	if (::isatty(STDOUT_FILENO) && ::isatty(STDERR_FILENO)) {
		_fileno_stderr = STDOUT_FILENO;
	}
}

PrintOut::~PrintOut()
{
	if (__colored) {
		//resetColor();
	}
	if (_prompted) {
		hidePrompt();
	}
}

PrintOut &PrintOut::global()
{
	static PrintOut po(STDOUT_FILENO);
	return po;
}

bool PrintOut::hasColors(PrintOut::Channel ch) const
{
	switch (ch) {
	case Channel::StdOut:
		return ::isatty(STDOUT_FILENO);
	case Channel::StdLog:
		return ::isatty(_fileno_stderr);
	case Channel::Interactive:
		return ::isatty(STDOUT_FILENO);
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

void PrintOut::writeToStdOut(Channel ch, const QString &str)
{
	QByteArray d = str.toUtf8();
	writeToStdOut(ch, d.data(), d.size());
}

void PrintOut::writeToStdOut(Channel ch, const char *data, qint64 len)
{
	if (_prompted) {
		hidePrompt();
	}
	write_stdout(data, len);
}

void PrintOut::writeToStdOutLn(Channel ch, const QString &str)
{
	writeToStdOut(ch, str+'\n');
}

void PrintOut::writeToStdOutLn(PrintOut::Channel ch, const LineBlock &lb)
{
	writeToStdOutLn(ch, lb.toString(hasColors(ch) ? LineBlock::RenderFormat::AnsiEscape:LineBlock::RenderFormat::Plain, 200, LineBlock::RenderOptions()));
}

void PrintOut::writeLog(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	writeToStdOutLn(Channel::StdLog, necrolog(type, context, msg, ::isatty(_fileno_stderr)));
}

void PrintOut::setStatusLine(const LineBlock &lb)
{
	_statLine = lb;
	if (!hasColors(Channel::StdOut)) {
		return;
	}
	writePrompt2(lb.toString(LineBlock::RenderFormat::AnsiEscape, terminalWidth(Channel::StdOut), LineBlock::RenderOptions()), -1);
}

void PrintOut::writePrompt2(const QString &str, int cursor)
{
	if (_prompted) {
		write_stdout("\r\033[K");
	}
	_prom = str;
	write_stdout(str.toUtf8());
	if (cursor >= 0) {
		write_stdout("\033[");
		write_stdout(QString::number(cursor).toLatin1().data());
		write_stdout("G");
	}
	_prompted = true;
}



void PrintOut::writeProgress(const QString &label, qint64 val, qint64 max)
{
	if (!::isatty(_fileno_stdout)) {
		return;
	}
	qint64 proc = 100 * val / max;
//	uint h = 0;
//	h = qHash(label, h);
//	h = qHash(proc, h);
//	if (h == __progressHash) {
//	}


	//if (__prompted) {
	//	hidePrompt();
	//}
	qx::io::LineBlockList bl;
	auto l = bl.addList();
	l.setBackgroundColor(Qt::green).setMargin(2);
	l.addString(label);
	//l->addString(QString("[%1/%2]").arg(proc, 4))->_margin = 2;
	l.addString(QString("[%1/%2]").arg(val).arg(max)).setMargin(2);

	if (max > 0) {
		bl.addProgress(val,max, 0).setMargin(1);
	}

	writePrompt2(bl.toString(LineBlock::RenderFormat::AnsiEscape, terminalWidth(Channel::StdOut), LineBlock::RenderOptions()) ,-1);
}

void PrintOut::writeProgressSize(const QString &label, qint64 val, qint64 max, qint64 alred)
{
	qx::io::LineBlockList bl;
	auto l = bl.addList();
	l.setBackgroundColor(Qt::green).setMargin(2);
	l.addString(label);
	//l->addString(QString("[%1/%2]").arg(proc, 4))->_margin = 2;
	l.addString(QString("[%1/%2]").arg(Utils::fileSizeToString(val)).arg(Utils::fileSizeToString(max))).setMargin(2);
	if (max > 0) {
		bl.addProgress(val,max, alred).setMargin(1);
	}

	writePrompt2(bl.toString(LineBlock::RenderFormat::AnsiEscape, terminalWidth(Channel::StdOut), LineBlock::RenderOptions()) ,-1);
}

void PrintOut::setProgress(const LineBlockPtr<LineBlockData> &lb)
{
	_progress = lb;
}

void PrintOut::hidePrompt()
{
	if (!_prompted) {
		return;
	}
	write_stdout("\033[0m\r\033[K");
	_prompted = false;
	//__progressHash = 0;
}

void PrintOut::finishPrompt()
{
	if (!_prompted) {
		return;
	}
	write_stdout("\033[0m\n");
	_prompted = false;
}

int PrintOut::terminalWidth(Channel ch)
{
	if (!hasColors(ch)) {
		return 1000;
	}
	struct winsize size;
	size.ws_col = 80;
	::ioctl(_fileno_stdout, TIOCGWINSZ, &size);
	return size.ws_col;
}

} // namespace io
} // namespace qx
