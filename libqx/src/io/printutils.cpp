#include "printutils.h"

#include "iostream.h"
#include "lineblock.h"
#include "../utils.h"
#include "../string/utils.h"

#include <QElapsedTimer>




namespace qx {
namespace io {

// green = 32
// yellow = "\033[33m"
// white = "\033[1;37m"
// gray = \033[37m
// cyan = \033[1;36m
// magenta = \033[1;35m
// red = \033[1;31m

// finish \033[0m




LineBlockList necrolog2(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	QElapsedTimer nn;
	nn.start();
	qint64 ms = nn.msecsSinceReference();
	LineBlockList lf;
	lf.addString(QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000))).setForegroundColor(Qt::green);
	if (context.file) {
		//out << Qt::yellow << '[' << context.file << ':' << context.line << ']';
		lf.addString(Qt::yellow, QString("[%1:%2]").arg(context.file).arg(context.line));
	}
	if (context.category && QLatin1String(context.category) != "default") {
		//out << Qt::white << '(' << context.category << ')';
		lf.addString(Qt::white) << '(' << context.category << ')';
	}
	QString msg2 = msg;
    if (msg.indexOf("{bt}") >= 0) {
        msg2.replace("{bt}", string::formatBacktraceForLogMessage(context.function));
	}

	switch (type) {
	case QtDebugMsg:
		lf.addString(Qt::gray, "|D|") << ' ' << msg2;
		break;
	case QtInfoMsg:
		lf.addString(Qt::cyan, "|I|") << ' ' << msg2;
		break;
	case QtWarningMsg:
		lf.addString(Qt::magenta, "|W|") << ' ' << msg2;
		break;
	case QtCriticalMsg:
		//out << Qt::red << "|E|";
		lf.addString(Qt::red, "|E|") << ' ' << msg2;
		break;
	case QtFatalMsg:
		//out << Qt::red << "|F|";
		lf.addString(Qt::red, "|F|") << ' ' << msg2;
		break;
	};
	return lf;
}

QString necrolog(QtMsgType type, const QMessageLogContext &context, const QString &msg, bool color)
{
	//bool old = lock();
	QElapsedTimer nn;
	nn.start();
	qint64 ms = nn.msecsSinceReference();
	//<< QDateTime::currentDateTime().toString("h:mm:ss.zzz");
	//LineFormater lf;

	LineBlockList lf;

	//TermOut out(io);
	//out << Qt::green << QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000));
	lf.addString(QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000))).setForegroundColor(Qt::green);

	if (context.file) {
		//out << Qt::yellow << '[' << context.file << ':' << context.line << ']';
		lf.addString(Qt::yellow, QString("[%1:%2]").arg(context.file).arg(context.line));
	}
	if (context.category && QLatin1String(context.category) != "default") {
		//out << Qt::white << '(' << context.category << ')';
		lf.addString(Qt::white) << '(' << context.category << ')';
	}
	QString msg2 = msg;
    if (msg.indexOf("{bt}") >= 0) {
        msg2.replace("{bt}", string::formatBacktraceForLogMessage(context.function));
	}

	switch (type) {
	case QtDebugMsg:
		//out << Qt::gray << "|D|";
		lf.addString(Qt::gray, "|D|") << ' ' << msg2;
		break;
	case QtInfoMsg:
		//out << Qt::cyan << "|I|";
		lf.addString(Qt::cyan, "|I|") << ' ' << msg2;
		break;
	case QtWarningMsg:
		//out << Qt::magenta << "|W|";
		lf.addString(Qt::magenta, "|W|") << ' ' << msg2;
		break;
	case QtCriticalMsg:
		//out << Qt::red << "|E|";
		lf.addString(Qt::red, "|E|") << ' ' << msg2;
		break;
	case QtFatalMsg:
		//out << Qt::red << "|F|";
		lf.addString(Qt::red, "|F|") << ' ' << msg2;
		break;
	}
	/*
	out << ' ';
	if (msg.indexOf("{bt}") >= 0) {
		QString msg2 = msg;
		msg2.replace("{bt}", formatBacktraceForLogMessage(context.function));
		out << msg2;
	}
	else {
		out << msg;
	}

	out << "\n";
	out.flush();

	if (type == QtFatalMsg) {
		// print bt
		QStringList bt = backtraceFramesForLogMessage(20);
		for (int i=0;i < bt.count();++i) {
			out << bt.at(i) << "\n";
		}
		out.flush();
	}
	*/
	return lf.toString(
				color ? LineBlock::RenderFormat::AnsiEscape:LineBlock::RenderFormat::Plain, 200, LineBlock::RenderOptions());
}









} // namespace io
} // namespace qx
