#ifndef QX_LOG_H
#define QX_LOG_H

#include "libqx_global.h"
#include <QDebug>
#include <QLoggingCategory>

namespace qx {

class LIBQX_EXPORT Log
{
public:
	Log();
	static void init();

	static Log *instance();
	// Specifies format of output console messages.
	// NOTE: QT_NO_DEBUG_OUTPUT - disables debug outputs completely!!!
	static void debugHandler(QtMsgType type, const QMessageLogContext& placement, const QString& message);
	static const char* typeToString(QtMsgType type);

	static QStringList catNames();

	void setFilter(QtMsgType type);

	QtMsgType min = QtInfoMsg;
	QMap<QString, QtMsgType> cats;
};

} // namespace qx

//#undef qDebug
//#undef qInfo
//#undef qWarning

#endif // QX_LOG_H
