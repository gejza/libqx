#ifndef QX_UTILS_H
#define QX_UTILS_H

#include "libqx_global.h"

#include <QJsonArray>
#include <QtGlobal>

struct QMetaObject;
class QObject;
class QJsonObject;

namespace qx {

class LIBQX_EXPORT Utils
{
public:
	static QString classNameString(const char* clsname);
	static QString classNameString(const QMetaObject* mo);

	static void loadJsonToObject(QObject* o, const QJsonObject& json);
	static void saveJsonFromObject(QJsonObject& json, const QObject* o);
	static QJsonObject saveJsonFromObject(const QObject* o);

	template<typename T>
	static QJsonArray saveJsonFromObjects(const QList<T*>& ol) {
		QJsonArray arr;
		for (auto* o : ol) {
			arr.append(saveJsonFromObject(o));
		}
		return arr;
	}

};

template<typename T>
inline QByteArray pack(const T& v) {
	return QByteArray::fromRawData((const char*)&v, sizeof(T));
}

template<typename T>
inline T unpack(const QByteArray& v) {
	Q_ASSERT(v.size() == sizeof(T));
	return *reinterpret_cast<const T*>(v.constData());
}

} // namespace qx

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

#endif // QX_UTILS_H
