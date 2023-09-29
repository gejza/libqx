#include "io/console.h"
#include "log.h"
#include "logprivate.h"
#include "cl/optionsdescription.h"
#include "cl/option.h"
#include "io/printout.h"

#include <QDir>
#include <QCoreApplication>
#include <QDateTime>
#include <QElapsedTimer>
#include <QLoggingCategory>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <QMutex>

Q_GLOBAL_STATIC(qx::LogPrivate, __logInstance)

namespace qx {

Log::Log()
{

}

void category_filter(QLoggingCategory *category)
{
    __logInstance->filter(category);
}

enum TTYColor {Black=0, Red, Green, Brown, Blue, Magenta, Cyan, LightGray,
			   Gray, LightRed, LightGreen, Yellow, LightBlue, LightMagenta, LightCyan, White};


QMutex mutex;

void message_handler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	//QElapsedTimer t;
	//t.start();
    if (!__logInstance.exists() || __logInstance->enable_stdout) {
		QMutexLocker locker(&mutex);
		io::PrintOut::global().writeLog(type, context, msg);
	}
    if (__logInstance.exists()) {
        for (auto it=__logInstance->outs.begin();it != __logInstance->outs.end();++it) {
			QMutexLocker locker(&mutex);
			(*it)->logMessage(type, context, msg);
		}
	}
//	tot_ns = t.nsecsElapsed();
//	tot_cnt++;
//	if (tot_cnt % 30 == 0) {
//		io::StdStream out;
//		QTextStream s(stdout);
//		s << (tot_ns / 1000) << "ns " << tot_cnt << "msgs " << (tot_ns / tot_cnt) << "ns/msg\n";

//	}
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
	qInstallMessageHandler(message_handler);
    __logInstance->install(category_filter);

	//QLoggingCategory category("driver.usb");
	//QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC, category().categoryName()).info(category).verbosity(5)
	//		<< "test1";

}

void Log::registerOutput(LogOutput *out, bool replace_con)
{
    __logInstance->outs.append(out);
	if (replace_con) {
        __logInstance->enable_stdout = false;
	}
}

void Log::unregisterOutput(LogOutput *out)
{
    __logInstance->outs.removeAll(out);
}

void Log::addOptions(cl::OptionsDescription &desc)
{
	desc.addCountOption("v,verbose", &Log::setVerboseLevel).setDescription(QCoreApplication::translate("log", "Verbose level"));
}

const char* Log::typeToString(QtMsgType type)
{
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

void Log::load(QSettings &s)
{
    __logInstance->load(s);
    __logInstance->install(category_filter);
}

void Log::save(QSettings &s)
{
    __logInstance->save(s);
}

QStringList Log::catNames()
{
    return __logInstance->cat.childs.keys();
}

static void traverseCat2(const QString& prefix, qx::LogCat& cat, QStringList& names)
{
    QHashIterator it(cat.childs);
    while (it.hasNext()) {
        it.next();
        auto n = prefix + it.key();
        names << n;
        traverseCat2(n+".", *it.value(), names);
    }
}

void Log::traverseCat(const QString& prefix, QStringList& names)
{
    traverseCat2(prefix, __logInstance->cat, names);
}

void Log::setLevel(const QString &cat, QtMsgType lvl)
{
	auto l = LogPrivate::levelFromMsgType(lvl);
	qInfo() << "Set" << cat << "to level" << level_to_string(l);
    __logInstance->cat.setLevel(cat.split('.'), l);
    __logInstance->install(category_filter);
	//QLoggingCategory::installFilter(category_filter);
}

void Log::setVerboseLevel(int lvl)
{
    __logInstance->verbose = lvl;
    __logInstance->install(category_filter);
}

void Log::setFilter(QtMsgType type)
{
	min = type;
    __logInstance->install(category_filter);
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
		fprintf(stderr, "exit\n");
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
