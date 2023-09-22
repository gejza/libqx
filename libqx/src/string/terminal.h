#ifndef QX_STRING_TERMINAL_H
#define QX_STRING_TERMINAL_H

#include "../libqx_global.h"
#include <Qt>

namespace qx {
namespace string {

QString LIBQX_EXPORT escColor(Qt::GlobalColor c, bool back = false);
QString LIBQX_EXPORT escColorReset();
int LIBQX_EXPORT totermcolor(Qt::GlobalColor c);

} // namespace string
} // namespace qx

#endif // QX_STRING_TERMINAL_H
