#ifndef QX_DB_DBENV_H
#define QX_DB_DBENV_H

#include "../libqx_global.h"

#include <QScopedPointer>
#include <functional>

QT_BEGIN_NAMESPACE
class QFileInfo;
class QLatin1String;
QT_END_NAMESPACE

namespace qx {
namespace db {

class DbEnvPrivate;

class LIBQX_EXPORT DbEnv
{
public:
	/*
	enum Db {
		DbPaths,
		DbContent,
		DbItems,
		DbResource,
		DbVideoInfo,
		DbCount,
	};
	*/
	typedef std::function<void(const QByteArray& hash, const QByteArray& data)> KeyEnumFunc;

	DbEnv();
	virtual ~DbEnv();
	void open(const QString& path);
	void addDb(int index, const char *name);

	QByteArray get(int db, const QByteArray& key, bool req);
	void put(int db, const QByteArray& key, const QByteArray& val);
	void close();
	void flush();
	void enumerate(int db, KeyEnumFunc ef);

	void printStat(int db);
protected:
	mutable QScopedPointer<DbEnvPrivate> d_ptr;
private:
	Q_DISABLE_COPY(DbEnv)
	Q_DECLARE_PRIVATE(DbEnv)
	//inline MediaInfoPrivate* d_func() const { return reinterpret_cast<MediaInfoPrivate *>(qGetPtrHelper(d_ptr)); }
	//friend class MediaInfoPrivate;
};

} // namespace db
} // namespace qx

#endif // QX_DB_DBENV_H
