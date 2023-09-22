#ifndef QX_STRING_FORMAT_H
#define QX_STRING_FORMAT_H

#include "../libqx_global.h"
#include <Qt>

namespace qx {
namespace string {

enum class TimeUnit {
    Seconds,
    MiliSeconds,
    NanoSeconds,
};

LIBQX_EXPORT QString fileSizeToString(qint64 size);
LIBQX_EXPORT QString nsecsToString(qint64 t);
LIBQX_EXPORT QString msecsToString(qint64 t);
LIBQX_EXPORT QString secsToString(qint64 t);
LIBQX_EXPORT QString timeToString(qint64 t, TimeUnit unit);
LIBQX_EXPORT QString avgToString(int n, qint64 t, TimeUnit tu);
LIBQX_EXPORT QString percentToString(qint64 v, qint64 tot);

LIBQX_EXPORT QString printable(const QByteArray& data);

} // namespace string
} // namespace qx

#endif // QX_STRING_FORMAT_H
