#include "printutils.h"

#include "iostream.h"
#include "lineblock.h"
#include "../utils.h"

#include <QElapsedTimer>
#include <QRegularExpression>

#ifndef Q_OS_ANDROID

#include <cxxabi.h>
#ifndef Q_OS_WIN
#include <execinfo.h>
#endif

#endif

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

QString formatBacktraceForLogMessage(const char *function);
QString formatBacktraceForLogMessage(const char *function);
static QStringList backtraceFramesForLogMessage(int frameCount);
Q_AUTOTEST_EXPORT QByteArray qCleanupFuncinfo(QByteArray info);

QString formatProgressBar(int proc1, int proc2, int width)
{
	QString ret;
	ret.append('[');
	width -= 2;
	int v1 = width * proc1 / 100;
	int v2 = width * proc2 / 100;
	for (int i=0;i < width;++i) {
		if (i < v1) {
			ret.append('+');
		}
		else if (i < v2) {
			ret.append('#');
		}
		else {
			ret.append('.');
		}
	}
	ret.append(']');
	return ret;
}

QString formatProgressBar2(qint64 val, qint64 max, int width)
{
	int proc = max > 0 ? val * 100 / max : 0;
	return QString("(%1,%2)").arg(val).arg(max)+formatProgressBar(0, proc, width);
}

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
		msg2.replace("{bt}", formatBacktraceForLogMessage(context.function));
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
		msg2.replace("{bt}", formatBacktraceForLogMessage(context.function));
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

QString formatBacktraceForLogMessage(const char *function)
{
	QString backtraceSeparator = "|";
	int backtraceDepth = 15;
	QStringList frames = backtraceFramesForLogMessage(backtraceDepth).mid(6);
	if (frames.isEmpty())
		return QString();
	// if the first frame is unknown, replace it with the context function
	if (function && frames.at(0).startsWith(QLatin1Char('?')))
		frames[0] = QString::fromUtf8(qCleanupFuncinfo(function));
	return frames.join(backtraceSeparator);
}

Q_AUTOTEST_EXPORT QByteArray qCleanupFuncinfo(QByteArray info)
{
	// Strip the function info down to the base function name
	// note that this throws away the template definitions,
	// the parameter types (overloads) and any const/volatile qualifiers.
	if (info.isEmpty())
		return info;
	int pos;
	// Skip trailing [with XXX] for templates (gcc), but make
	// sure to not affect Objective-C message names.
	pos = info.size() - 1;
	if (info.endsWith(']') && !(info.startsWith('+') || info.startsWith('-'))) {
		while (--pos) {
			if (info.at(pos) == '[')
				info.truncate(pos);
		}
	}
	// operator names with '(', ')', '<', '>' in it
	static const char operator_call[] = "operator()";
	static const char operator_lessThan[] = "operator<";
	static const char operator_greaterThan[] = "operator>";
	static const char operator_lessThanEqual[] = "operator<=";
	static const char operator_greaterThanEqual[] = "operator>=";
	// canonize operator names
	info.replace("operator ", "operator");
	// remove argument list
	forever {
		int parencount = 0;
		pos = info.lastIndexOf(')');
		if (pos == -1) {
			// Don't know how to parse this function name
			return info;
		}
		// find the beginning of the argument list
		--pos;
		++parencount;
		while (pos && parencount) {
			if (info.at(pos) == ')')
				++parencount;
			else if (info.at(pos) == '(')
				--parencount;
			--pos;
		}
		if (parencount != 0)
			return info;
		info.truncate(++pos);
		if (info.at(pos - 1) == ')') {
			if (info.indexOf(operator_call) == pos - (int)strlen(operator_call))
				break;
			// this function returns a pointer to a function
			// and we matched the arguments of the return type's parameter list
			// try again
			info.remove(0, info.indexOf('('));
			info.chop(1);
			continue;
		} else {
			break;
		}
	}
	// find the beginning of the function name
	int parencount = 0;
	int templatecount = 0;
	--pos;
	// make sure special characters in operator names are kept
	if (pos > -1) {
		switch (info.at(pos)) {
		case ')':
			if (info.indexOf(operator_call) == pos - (int)strlen(operator_call) + 1)
				pos -= 2;
			break;
		case '<':
			if (info.indexOf(operator_lessThan) == pos - (int)strlen(operator_lessThan) + 1)
				--pos;
			break;
		case '>':
			if (info.indexOf(operator_greaterThan) == pos - (int)strlen(operator_greaterThan) + 1)
				--pos;
			break;
		case '=': {
			int operatorLength = (int)strlen(operator_lessThanEqual);
			if (info.indexOf(operator_lessThanEqual) == pos - operatorLength + 1)
				pos -= 2;
			else if (info.indexOf(operator_greaterThanEqual) == pos - operatorLength + 1)
				pos -= 2;
			break;
		}
		default:
			break;
		}
	}
	while (pos > -1) {
		if (parencount < 0 || templatecount < 0)
			return info;
		char c = info.at(pos);
		if (c == ')')
			++parencount;
		else if (c == '(')
			--parencount;
		else if (c == '>')
			++templatecount;
		else if (c == '<')
			--templatecount;
		else if (c == ' ' && templatecount == 0 && parencount == 0)
			break;
		--pos;
	}
	info = info.mid(pos + 1);
	// remove trailing '*', '&' that are part of the return argument
	while ((info.at(0) == '*')
		   || (info.at(0) == '&'))
		info = info.mid(1);
	// we have the full function name now.
	// clean up the templates
	while ((pos = info.lastIndexOf('>')) != -1) {
		if (!info.contains('<'))
			break;
		// find the matching close
		int end = pos;
		templatecount = 1;
		--pos;
		while (pos && templatecount) {
			char c = info.at(pos);
			if (c == '>')
				++templatecount;
			else if (c == '<')
				--templatecount;
			--pos;
		}
		++pos;
		info.remove(pos, end - pos + 1);
	}
	return info;
}

QStringList backtraceFramesForLogMessage(int frameCount)
{
	QStringList result;
#ifndef Q_OS_WIN
	if (frameCount == 0)
		return result;
	// The results of backtrace_symbols looks like this:
	//    /lib/libc.so.6(__libc_start_main+0xf3) [0x4a937413]
	// The offset and function name are optional.
	// This regexp tries to extract the library name (without the path) and the function name.
	// This code is protected by QMessagePattern::mutex so it is thread safe on all compilers
	static const QRegularExpression rx(QStringLiteral("^(?:[^(]*/)?([^(/]+)\\(([^+]*)(?:[\\+[a-f0-9x]*)?\\) \\[[a-f0-9x]*\\]$"));
	QVarLengthArray<void*, 32> buffer(8 + frameCount);
	int n = ::backtrace(buffer.data(), buffer.size());
	if (n > 0) {
		int numberPrinted = 0;
		for (int i = 0; i < n && numberPrinted < frameCount; ++i) {
			QScopedPointer<char*, QScopedPointerPodDeleter> strings(backtrace_symbols(buffer.data() + i, 1));
			QString trace = QString::fromLatin1(strings.data()[0]);
			QRegularExpressionMatch m = rx.match(trace);
			if (m.hasMatch()) {
				QString library = m.captured(1);
				QString function = m.captured(2);
				// skip the trace from QtCore that are because of the qDebug itself
				if (!numberPrinted && library.contains(QLatin1String("Qt5Core"))
						&& (function.isEmpty() || function.contains(QLatin1String("Message"), Qt::CaseInsensitive)
							|| function.contains(QLatin1String("QDebug")))) {
					continue;
				}
				if (function.startsWith(QLatin1String("_Z"))) {
					QScopedPointer<char, QScopedPointerPodDeleter> demangled(
								abi::__cxa_demangle(function.toUtf8(), 0, 0, 0));
					if (demangled)
						function = QString::fromUtf8(qCleanupFuncinfo(demangled.data()));
				}
				if (function.isEmpty()) {
					result.append(QLatin1Char('?') + library + QLatin1Char('?'));
				} else {
					result.append(function);
				}
			} else {
				if (numberPrinted == 0) {
					// innermost, unknown frames are usually the logging framework itself
					continue;
				}
				result.append(QStringLiteral("???"));
			}
			numberPrinted++;
		}
	}
#endif
	return result;
}

QString escColor(Qt::GlobalColor c, bool back)
{
	int tc = totermcolor(c);
	if (tc < 0) {
		return QString();
	}
	QString ret("\033[");
	if (tc >= 10) {
		ret += "1;";
	}
	else {
		ret += "0;";
	}
	int cc = (tc % 10) + 30;
	if (back) cc += 10;
	ret += QString::number(cc);
	ret.append('m');
	return ret;
}

QString escColorReset()
{
	return qsl("\033[0m");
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

} // namespace io
} // namespace qx
