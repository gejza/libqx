#ifndef LIBQX_GLOBAL_H
#define LIBQX_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(LIBQX_LIBRARY)
#  define LIBQX_EXPORT Q_DECL_EXPORT
#else
#  define LIBQX_EXPORT Q_DECL_IMPORT
#endif

#ifndef QSL

// Thin macro wrapper for literal strings.
// They are much more memory efficient and faster.
// Use it for all literals except for two cases:
//  a) Methods which take QLatin1String (use QLatin1String for literal argument too),
//  b) Construction of empty literals "", use QString() instead of QStringLiteral("").
#define QSL(x) QStringLiteral(x)
#endif
#ifndef qsl
#define qsl(x) QSL(x)
#endif

#endif // LIBQX_GLOBAL_H
