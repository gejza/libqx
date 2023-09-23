#ifndef QX_STRING_UTILS_H
#define QX_STRING_UTILS_H

#include "../libqx_global.h"
#include <Qt>

namespace qx {
namespace string {

LIBQX_EXPORT QString formatBacktraceForLogMessage(const char *function);
LIBQX_EXPORT QStringList backtraceFramesForLogMessage(int frameCount);

} // namespace string
} // namespace qx

#endif // QX_STRING_UTILS_H
