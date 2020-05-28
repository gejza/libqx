#include "stdstream.h"

#include <QElapsedTimer>
#include <unistd.h>
#include <iostream>

namespace qx {

namespace  {
bool __prompted = false;
bool __colored = false;

void write_stdout(const char *data, qint64 len = -1)
{
	if (len < 0) {
		len = ::strlen(data);
	}
	::write(STDOUT_FILENO, data, len);
}

void hide_prompt()
{
	if (!__prompted) {
		return;
	}
	write_stdout("\033[0m\r\033[K");
	__prompted = false;
}

void reset_color()
{
	if (__colored) {
		write_stdout("\033[0m");
		__colored = false;
	}
}

void finish_prompt()
{
	if (!__prompted) {
		return;
	}
	write_stdout("\033[0m\n");
	__prompted = false;
}

}

void StdStream::writeToOut(char c)
{
	writeToOut(&c, 1);
}

void StdStream::writeToOut(const QString &str)
{
	QByteArray d = str.toUtf8();
	writeToOut(d.data(), d.size());
}

void StdStream::writeToOut(const char *data, qint64 len)
{
	if (__prompted) {
		hide_prompt();
	}
	write_stdout(data, len);
}

StdStream::StdStream(QObject *parent)
	: Super(parent)
{
	open(WriteOnly);
}

StdStream::~StdStream()
{
	if (__colored) {
		reset_color();
	}
	if (__prompted) {
		hide_prompt();
	}
}

qint64 StdStream::writeData(const char *data, qint64 len)
{
	writeToOut(data, len);
	return len;
}

bool StdStream::atEnd() const
{
	return std::cin.eof();
}

// green = 32
// yellow = "\033[33m"
// white = "\033[1;37m"
// gray = \033[37m
// cyan = \033[1;36m
// magenta = \033[1;35m
// red = \033[1;31m

// finish \033[0m

void StdStream::necrolog(QIODevice *io, QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	//bool old = lock();
	QElapsedTimer nn;
	nn.start();
	qint64 ms = nn.msecsSinceReference();
	//<< QDateTime::currentDateTime().toString("h:mm:ss.zzz");
	TermOut out(io);
	out << Qt::green << QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000));
	if (context.file) {
		out << Qt::yellow << '[' << context.file << ':' << context.line << ']';
	}
	if (context.category && QLatin1String(context.category) != "default") {
		out << Qt::white << '(' << context.category << ')';
	}
	switch (type) {
	case QtDebugMsg:
		out << Qt::gray << "|D|";
		break;
	case QtInfoMsg:
		out << Qt::cyan << "|I|";
		break;
	case QtWarningMsg:
		out << Qt::magenta << "|W|";
		break;
	case QtCriticalMsg:
		out << Qt::red << "|E|";
		break;
	case QtFatalMsg:
		out << Qt::red << "|F|";
		break;
	}
	out << ' ';
	out << msg;
	out << "\n";
	out.flush();
//	if (old) {
//		unlock();
	//	}
}


void StdStream::logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	necrolog(this, type, context, msg);
}

void StdStream::writePrompt(const QString &str)
{
	write_stdout(str.toUtf8());
	__prompted = true;
}

void StdStream::hidePrompt()
{
	hide_prompt();
}

void StdStream::finishPrompt()
{
	finish_prompt();
}

bool StdStream::isPrompted() const
{
	return __prompted;
}

int totermcolor(Qt::GlobalColor c)
{
	// černá	červená	zelená	žlutá	modrá	fialová	azurová	bílá
	switch (c) {
	case Qt::black: return 0;
	case Qt::white: return 17;
	case Qt::darkGray: return 7;
	case Qt::gray: return 7;
	case Qt::lightGray: return 7;
	case Qt::red: return 11;
	case Qt::green: return 12;
	case Qt::blue: return 14;
	case Qt::cyan: return 16;
	case Qt::magenta: return 15;
	case Qt::yellow: return 13;
	case Qt::darkRed: return 1;
	case Qt::darkGreen: return 2;
	case Qt::darkBlue: return 4;
	case Qt::darkCyan: return 6;
	case Qt::darkMagenta: return 5;
	case Qt::darkYellow: return 3;
	default: return -1;
	};
}

void StdStream::setColor(Qt::GlobalColor c)
{
	if (!::isatty(STDIN_FILENO)) {
		return;
	}
	int tc = totermcolor(c);
	if (tc < 0) {
		return;
	}
	sync();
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

void StdStream::resetColor()
{
	reset_color();
}

} // namespace qx
