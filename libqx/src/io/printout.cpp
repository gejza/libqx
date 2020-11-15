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
	: _fileno(fileno)
{
	__colored = ::isatty(fileno) != 0;
}

PrintOut::~PrintOut()
{
	if (__colored) {
		resetColor();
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

void PrintOut::write_stdout(const char *data, qint64 len)
{
	if (len < 0) {
		len = ::strlen(data);
	}
	::write(STDOUT_FILENO, data, len);
}

void PrintOut::writeToOut(char c)
{
	writeToOut(&c, 1);
}

void PrintOut::writeToOut(const QString &str)
{
	QByteArray d = str.toUtf8();
	writeToOut(d.data(), d.size());
}

void PrintOut::writeToOut(const char *data, qint64 len)
{
	bool p = _prompted;
	if (_prompted) {
		hidePrompt();
	}
	write_stdout(data, len);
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
	l->setBackgroundColor(Qt::green)._margin = 2;
	l->addString(label);
	//l->addString(QString("[%1/%2]").arg(proc, 4))->_margin = 2;
	l->addString(QString("[%1/%2]").arg(val).arg(max))->_margin = 2;

	if (max > 0) {
		bl.addProgress(val,max, 0)->_margin = 1;
	}

	writePrompt2(bl.toString(LineBlock::RenderFormat::AnsiEscape, terminalWidth(), LineBlock::RenderOptions()) ,-1);
}

void PrintOut::writeProgressSize(const QString &label, qint64 val, qint64 max, qint64 alred)
{
	qx::io::LineBlockList bl;
	auto l = bl.addList();
	l->setBackgroundColor(Qt::green)._margin = 2;
	l->addString(label);
	//l->addString(QString("[%1/%2]").arg(proc, 4))->_margin = 2;
	l->addString(QString("[%1/%2]").arg(Utils::fileSizeToString(val)).arg(Utils::fileSizeToString(max)))->_margin = 2;
	if (max > 0) {
		bl.addProgress(val,max, alred)->_margin = 1;
	}

	writePrompt2(bl.toString(LineBlock::RenderFormat::AnsiEscape, terminalWidth(), LineBlock::RenderOptions()) ,-1);
}

void PrintOut::setColor(Qt::GlobalColor c)
{
	if (!::isatty(_fileno)) {
		return;
	}
	int tc = totermcolor(c);
	if (tc < 0) {
		return;
	}
	::sync();
	writeToOut("\033[");
	if (tc >= 10) {
		writeToOut("1;");
	}
	else {
		writeToOut("0;");
	}
	writeToOut(QString::number((tc % 10) + 30));
	writeToOut("m");
	__colored = true;
}

void PrintOut::resetColor()
{
	if (__colored) {
		write_stdout("\033[0m");
		__colored = false;
	}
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

int PrintOut::terminalWidth()
{
	struct winsize size;
	size.ws_col = 80;
	::ioctl(_fileno, TIOCGWINSZ, &size);
	return size.ws_col;
}

} // namespace io
} // namespace qx
