#ifndef LIBQXDB_GLOBAL_H
#define LIBQXDB_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(LIBQXDB_LIBRARY)
#  define LIBQXDB_EXPORT Q_DECL_EXPORT
#else
#  define LIBQXDB_EXPORT Q_DECL_IMPORT
#endif

#endif // LIBQXDB_GLOBAL_H
