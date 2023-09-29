#ifndef QX_STRING_FORMAT_H
#define QX_STRING_FORMAT_H

#include "../libqx_global.h"
#include <QLocale>
#include <QMetaEnum>
#include <Qt>

namespace qx {
namespace string {

///////////////////////////////////////////////
/// Time
enum class TimeUnit {
    Seconds,
    MiliSeconds,
    NanoSeconds,
};
LIBQX_EXPORT QString nsecsToString(qint64 t);
LIBQX_EXPORT QString msecsToString(qint64 t);
LIBQX_EXPORT QString secsToString(qint64 t);
LIBQX_EXPORT QString timeToString(qint64 t, TimeUnit unit);

template<typename TT>
QString durationToString(TT t);

template<>
inline QString durationToString(std::chrono::nanoseconds t)
{
    return nsecsToString(t.count());
}

template<>
inline QString durationToString(std::chrono::milliseconds t)
{
    return msecsToString(t.count());
}

template<>
inline QString durationToString(std::chrono::seconds t)
{
    return secsToString(t.count());
}

//////////////////////////////////////////////////////////
/// Object

LIBQX_EXPORT QString objectName(const QObject* obj);

LIBQX_EXPORT QString classNameString(const char* clsname);
LIBQX_EXPORT QString classNameString(const QMetaObject* mo);

LIBQX_EXPORT QString fileSizeToString(qint64 size);

LIBQX_EXPORT QString avgToString(int n, qint64 t, TimeUnit tu);
LIBQX_EXPORT QString percentToString(qint64 v, qint64 tot);

LIBQX_EXPORT QString formatProgressBar(int proc1, int proc2, int width);
LIBQX_EXPORT QString formatProgressBar2(qint64 val, qint64 max, int width);

template<typename T>
inline QString printable(const T& t) {
    if constexpr (std::is_enum_v<T>) {
        return QMetaEnum::fromType<T>().valueToKey(static_cast<int>(t));
    } else {
        return QLocale().toString(t);
    }
}

LIBQX_EXPORT QString printable(const QByteArray& data);

inline QString printable(const QString& s) {
    return s;
}

inline QString printable(const char* t) {
    return QString::fromUtf8(t);
}

template<typename T>
requires  std::is_base_of_v<QObject, T>
inline QString printable(const T* o) {
    return objectName(o);
}

template<typename T>
requires  std::is_base_of_v<QMetaObject, T>
inline QString printable(const T* o) {
    return classNameString(o);
}

template<typename T>
requires (!std::is_const_v<T>)
QString printable(T* p) {
    return printable(const_cast<const T*>(p));
}

} // namespace string
} // namespace qx

#endif // QX_STRING_FORMAT_H
