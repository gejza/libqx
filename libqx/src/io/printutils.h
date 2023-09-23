#ifndef QX_IO_PRINTUTILS_H
#define QX_IO_PRINTUTILS_H

#include "../libqx_global.h"
#include <Qt>

class QIODevice;

namespace qx {
namespace io {

class LineBlockList;

LineBlockList LIBQX_EXPORT necrolog2(QtMsgType type, const QMessageLogContext &context, const QString &msg);
QString LIBQX_EXPORT necrolog(QtMsgType type, const QMessageLogContext &context, const QString &msg, bool color);



} // namespace io
} // namespace qx

#endif // QX_IO_PRINTUTILS_H
