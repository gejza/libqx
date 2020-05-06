#ifndef LIBQX_GLOBAL_H
#define LIBQX_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(LIBQX_LIBRARY)
#  define LIBQX_EXPORT Q_DECL_EXPORT
#else
#  define LIBQX_EXPORT Q_DECL_IMPORT
#endif

#endif // LIBQX_GLOBAL_H
