#ifndef QX_LOG_H
#define QX_LOG_H

#include "libqx_global.h"
#include <QDebug>
#include <QLoggingCategory>

class QSettings;

namespace qx {

namespace cl { class OptionsDescription; }

class LogOutput
{
public:
	virtual ~LogOutput() {}
	virtual void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) = 0;
};

class LIBQX_EXPORT Log
{
public:
	Log();
	static void init();
	static void registerOutput(LogOutput* out, bool replace_con);
	static void unregisterOutput(LogOutput* out);

	static void addOptions(cl::OptionsDescription& desc);
	//static Log *instance();
	// Specifies format of output console messages.
	// NOTE: QT_NO_DEBUG_OUTPUT - disables debug outputs completely!!!
	static void debugHandler(QtMsgType type, const QMessageLogContext& placement, const QString& message);
	static const char* typeToString(QtMsgType type);

	static void load(QSettings& s);
	static void save(QSettings& s);

	static QStringList catNames();
    static void traverseCat(const QString& prefix, QStringList& names);

	static void setLevel(const QString& cat, QtMsgType lvl);
	static void setVerboseLevel(int lvl);

	void setFilter(QtMsgType type);

	QtMsgType min = QtInfoMsg;

};

} // namespace qx

//NETED Q_DECLARE_INTERFACE(qx::LogOutput, "qx.log.output")

//#undef qDebug
//#undef qInfo
//#undef qWarning

#endif // QX_LOG_H
