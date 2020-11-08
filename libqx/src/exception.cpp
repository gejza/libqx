#include "exception.h"

#include <QString>
#include <QDebug>
#include <QMessageLogger>

namespace qx {

Exception::Exception(const QString &msg, const char *file, int line, const char *function)
	: error_message(msg.toStdString())
{
	QMessageLogger(file, line, function).warning() << msg;
}

} // namespace qx
