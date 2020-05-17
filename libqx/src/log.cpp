#include "console.h"
#include "log.h"

#include <QDir>

#include <QCoreApplication>
#include <QDateTime>
#include <QElapsedTimer>
#include <QLoggingCategory>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>

Q_GLOBAL_STATIC(qx::Log, __log)

namespace qx {

Log::Log()
{

}

QLoggingCategory::CategoryFilter oldCategoryFilter;

int toprior(QtMsgType type)
{
	switch (type) {
	case QtInfoMsg: return 1;
	case QtWarningMsg: return 2;
	case QtCriticalMsg: return 3;
	case QtFatalMsg: return 4;
	default:
		 return 0;
	};
}

QtMsgType isless(QtMsgType t1, QtMsgType t2)
{
	return toprior(t1) < toprior(t2) ? t2 : t1;
}

void myCategoryFilter(QLoggingCategory *category)
{
	QtMsgType lvl = isless(__log->min, __log->cats.value(category->categoryName(), QtDebugMsg));
	category->setEnabled(QtDebugMsg, isless(lvl, QtDebugMsg) == QtDebugMsg);
	category->setEnabled(QtInfoMsg, isless(lvl, QtInfoMsg) == QtInfoMsg);
//	category->setEnabled(QtWarningMsg, isless(lvl, QtWarningMsg) == QtWarningMsg);
//	category->setEnabled(QtCriticalMsg, isless(lvl, QtCriticalMsg) == QtCriticalMsg);
//	category->setEnabled(QtFatalMsg, isless(lvl, QtFatalMsg) == QtFatalMsg);
	__log->cats.insert(category->categoryName(), QtDebugMsg);
	// configure driver.usb category here, otherwise forward to to default filter.
//	if (qstrcmp(category->categoryName(), "qx.net") == 0) {
//		category->setEnabled(QtDebugMsg, true);
//	}
//	else if (oldCategoryFilter) {
//		oldCategoryFilter(category);
//	}
}

//#if !defined(QT_NO_INFO_OUTPUT)
//#  define qCInfo(category, ...) \
//    for (bool qt_category_enabled = category().isInfoEnabled(); qt_category_enabled; qt_category_enabled = false) \
//        QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC, category().categoryName()).info(__VA_ARGS__)
//#else
//#  define qCInfo(category, ...) QT_NO_QDEBUG_MACRO()
//#endif

enum TTYColor {Black=0, Red, Green, Brown, Blue, Magenta, Cyan, LightGray,
			   Gray, LightRed, LightGreen, Yellow, LightBlue, LightMagenta, LightCyan, White};

void necrolog(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
//	if (context.category) {
//		QtMsgType t2 = __log->min;
//		if (toprior(type) < toprior(__log->min)) {
//			return;
//		}
//		QtMsgType ml = __log->cats.value(context.category, QtWarningMsg);
//		if (toprior(type) < toprior(ml)) {
//			return;
//		}
//	}
	bool old = Console::lock();
	QElapsedTimer nn;
	nn.start();
	qint64 ms = nn.msecsSinceReference();
	//<< QDateTime::currentDateTime().toString("h:mm:ss.zzz");
	Console::out() << "\033[32m" << QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000));
	if (context.file) {
		Console::out() << "\033[33m" << '[' << context.file << ':' << context.line << ']';
	}
	if (context.category) {
		Console::out() << "\033[1;37m" << '(' << context.category << ')';
	}
	switch (type) {
	case QtDebugMsg:
		Console::out() << "\033[37m|D|";
		break;
	case QtInfoMsg:
		Console::out() << "\033[1;36m|I|";
		break;
	case QtWarningMsg:
		Console::out() << "\033[1;35m|W|";
		break;
	case QtCriticalMsg:
		Console::out() << "\033[1;31m|E|";
		break;
	case QtFatalMsg:
		Console::out() << "\033[1;31m|F|";
		break;
	}
	Console::out() << ' ';
	Console::out() << msg;
	Console::out() << "\033[0m\n";
	Console::out().flush();
	if (old) {
		Console::unlock();
	}
}

void Log::init()
{
	/*
	qSetMessagePattern("\033[32m%{time h:mm:ss.zzz}"
					   "%{if-category}\033[32m %{category}:%{endif} "
					   "%{if-debug}\033[34m%{function}%{endif}"
					   "%{if-warning}\033[31m%{backtrace depth=3}%{endif}"
					   "%{if-critical}\033[31m%{backtrace depth=3}%{endif}"
					   "%{if-fatal}\033[31m%{backtrace depth=3}%{endif}"
					   "\033[0m %{message}"
					   " \e[33m%{function}\033[0m");
	*/
	qInstallMessageHandler(necrolog);
	oldCategoryFilter = QLoggingCategory::installFilter(myCategoryFilter);
	//QLoggingCategory category("driver.usb");
	//QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC, category().categoryName()).info(category).verbosity(5)
	//		<< "test1";

}

Log* Log::instance()
{
	return __log;
}

void myMessageOutput(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{


	QByteArray localMsg = msg.toLocal8Bit();
	const char *file = context.file ? context.file : "";
	const char *function = context.function ? context.function : "";
	//const char *cat = context.category ? context.category : "<def>";
	switch (type) {
	case QtDebugMsg:
		fprintf(stderr, "Debug: %s (%s:%u, %s)\n", localMsg.constData(), file, context.line, function);
		break;
	case QtInfoMsg:
		fprintf(stderr, "Info: %s (%s:%u, %s)\n", localMsg.constData(), file, context.line, function);
		break;
	case QtWarningMsg:
		fprintf(stderr, "Warning: %s (%s:%u, %s)\n", localMsg.constData(), file, context.line, function);
		break;
	case QtCriticalMsg:
		fprintf(stderr, "Critical: %s (%s:%u, %s)\n", localMsg.constData(), file, context.line, function);
		break;
	case QtFatalMsg:
		fprintf(stderr, "Fatal: %s (%s:%u, %s)\n", localMsg.constData(), file, context.line, function);
		break;
	}


}

const char* Log::typeToString(QtMsgType type) {
  switch (type) {
	case QtDebugMsg:
	  return "DEBUG";

	case QtWarningMsg:
	  return "WARNING";

	case QtCriticalMsg:
	  return "CRITICAL";

	case QtFatalMsg:
	default:
	  return "FATAL (terminating application)";
  }
}

QStringList Log::catNames()
{
	return __log->cats.keys();
}

void Log::setFilter(QtMsgType type)
{
	min = type;
	oldCategoryFilter = QLoggingCategory::installFilter(myCategoryFilter);
}

void Log::debugHandler(QtMsgType type, const QMessageLogContext& ctx, const QString& message) {
#ifndef QT_NO_DEBUG_OUTPUT

	const char* type_string = typeToString(type);

	std::time_t t = std::time(nullptr);
	char mbstr[32];

	std::strftime(mbstr, sizeof(mbstr), "%y/%d/%m %H:%M:%S", std::localtime(&t));

	const char *cat = ctx.category ? ctx.category : "<def>";
  //  if (instance()->targetFile().isEmpty()) {

	  // Write to console.
	  if (ctx.file == 0 || ctx.function == 0 || ctx.line < 0) {
		fprintf(stderr, "[%s] %s: %s (%s)\n", cat, type_string, qPrintable(message), mbstr);
	  }
	  else {
		fprintf(stderr, "[%s] %s (%s)\n  Type: %s\n  File: %s (line %d)\n  Function: %s\n\n",
				cat, qPrintable(message), mbstr, type_string, ctx.file, ctx.line, ctx.function);
	  }
  //  else {
  //	if (file == 0 || function == 0 || line < 0) {
  //	  instance()->targetFileHandle()->write(QString("[%1] %2: %3 (%4)\n").arg(APP_LOW_NAME, type_string, message, mbstr).toUtf8());
  //	}
  //	else {
  //	  instance()->targetFileHandle()->write(QString("[%1] %2 (%3)\n  Type: %4\n  File: %5 (line %6)\n  Function: %7\n\n")
  //											.arg(APP_LOW_NAME, message, mbstr, type_string,
  //												 file, QString::number(line), function).toUtf8());
  //	}

  //	instance()->targetFileHandle()->flush();
  //  }

	if (type == QtFatalMsg) {
	  qApp->exit(EXIT_FAILURE);
	}


  //performLog(qPrintable(message), type, placement.file, placement.function, placement.line);
#else
  Q_UNUSED(type)
  Q_UNUSED(placement)
  Q_UNUSED(message)
#endif
}

} // namespace qx
