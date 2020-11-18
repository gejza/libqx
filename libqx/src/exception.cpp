#include "exception.h"

#include <QString>
#include <QDebug>
#include <QMessageLogger>

namespace qx {

Exception::Exception(const QString &msg, const char *_file, int _line, const char *_function)
	: error_message(msg.toStdString()), src(_file, _line, _function)
{
}

} // namespace qx

QDebug LIBQX_EXPORT operator<<(QDebug debug, const qx::SourceInfo &src)
{
	QDebugStateSaver saver(debug);
	debug.nospace() << '[' << src.file << ":" << src.line << ":" << src.function << ']';
	return debug;
}

