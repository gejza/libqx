#include "log.h"

#include <QDir>

#include <QCoreApplication>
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

void myCategoryFilter(QLoggingCategory *category)
{
	// configure driver.usb category here, otherwise forward to to default filter.
	if (qstrcmp(category->categoryName(), "qx.net") == 0) {
		category->setEnabled(QtDebugMsg, true);
	}
	else if (oldCategoryFilter) {
		oldCategoryFilter(category);
	}
}

//#if !defined(QT_NO_INFO_OUTPUT)
//#  define qCInfo(category, ...) \
//    for (bool qt_category_enabled = category().isInfoEnabled(); qt_category_enabled; qt_category_enabled = false) \
//        QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC, category().categoryName()).info(__VA_ARGS__)
//#else
//#  define qCInfo(category, ...) QT_NO_QDEBUG_MACRO()
//#endif

void Log::init()
{

	qSetMessagePattern("\033[32m%{time h:mm:ss.zzz}"
					   "%{if-category}\033[32m %{category}:%{endif} "
					   "%{if-debug}\033[34m%{function}%{endif}"
					   "%{if-warning}\033[31m%{backtrace depth=3}%{endif}"
					   "%{if-critical}\033[31m%{backtrace depth=3}%{endif}"
					   "%{if-fatal}\033[31m%{backtrace depth=3}%{endif}"
					   "\033[0m %{message}"
					   " \e[33m%{function}");
	//qInstallMessageHandler(qx::Log::debugHandler);
	//oldCategoryFilter = QLoggingCategory::installFilter(myCategoryFilter);
	//QLoggingCategory category("driver.usb");
	//QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC, category().categoryName()).info(category).verbosity(5)
	//		<< "test1";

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
