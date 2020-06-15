#ifndef LIBQXEXT_GLOBAL_H
#define LIBQXEXT_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(LIBQXEXT_LIBRARY)
#  define LIBQXEXT_EXPORT Q_DECL_EXPORT
#else
#  define LIBQXEXT_EXPORT Q_DECL_IMPORT
#endif

#endif // LIBQXEXT_GLOBAL_H
