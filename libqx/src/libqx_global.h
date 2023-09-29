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

#if __has_cpp_attribute(nodiscard) && (!defined(Q_CC_CLANG) || __cplusplus > 201402L) // P0188R1
// Can't use [[nodiscard]] with Clang and C++11/14, see https://bugs.llvm.org/show_bug.cgi?id=33518
#define QX_NODISCARD [[nodiscard]]
#endif

#if __has_cpp_attribute(maybe_unused)
#define QX__UNUSED [[maybe_unused]]
#endif

#if __has_cpp_attribute(noreturn)
#define QX_NORETURN [[noreturn]]
#endif

#if __has_cpp_attribute(deprecated)
#define QX_DEPRECATED [[deprecated]]
#endif

#endif // LIBQX_GLOBAL_H
