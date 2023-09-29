#ifndef QX_DB_DBENV_H
#define QX_DB_DBENV_H

#include "../libqxdb_global.h"

#include <QObject>
#include <QScopedPointer>
#include <QSharedPointer>
#include <functional>

#include <qx/db/idb.h>
#include <qx/exception.h>

QT_BEGIN_NAMESPACE
class QFileInfo;
class QLatin1String;
QT_END_NAMESPACE

namespace qx {
class Stats;
namespace db {

class DbTrxPrivate;
class DbEnvPrivate;
class DbCursorPrivate;

class LIBQXDB_EXPORT DbException : public Exception
{
	using Super = Exception;
public:
	DbException(int n, const char *_file, int _line, const char *_function);
	int err = 0;
};

class LIBQXDB_EXPORT DbTrx
{
	Q_DECLARE_PRIVATE(DbTrx)
public:
	explicit DbTrx();
	DbTrx(DbTrxPrivate* priv);

	//DbTrx& operator=(DbTrx&& o);

	void commit();
	void abort();
private:
	mutable QSharedPointer<DbTrxPrivate> d_ptr;
};

class LIBQXDB_EXPORT DbCursor : public ICursor
{
	Q_DECLARE_PRIVATE(DbCursor)
public:
	explicit DbCursor();
	DbCursor(DbCursor&&) = default;
	DbCursor(DbCursorPrivate* priv);

	DbCursor& operator=(DbCursor&& o);

    bool next() override;
    QByteArray key() const override;
    QByteArray value() const override;
    void close() override;

private:
	mutable QSharedPointer<DbCursorPrivate> d_ptr;
};

class LIBQXDB_EXPORT DbEnv : public QObject
{
	Q_OBJECT

	using Super = QObject;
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
	using KeyDataEnumFunc = std::function<void(const QByteArray& key, const QByteArray& data)>;
	using KeyEnumFunc = std::function<void(const QByteArray& key)>;

	DbEnv(bool enable_trx, QObject *parent=nullptr);
	~DbEnv() override;

	bool open(const QString& path);
	enum class DbType {
		BTree,
		Hash,
	};

	void registerDb(int index, const char *name, DbType type, bool enable_dup = false);
	void registerSequence(int index, int db, const char *key, int start);

	void setStats(Stats* stats);

	QByteArray get(int db, const QByteArray& key, bool req, bool for_write = false);
	void put(int db, const QByteArray& key, const QByteArray& val, bool no_dup = false);
	void rem(int db, const QByteArray& key, bool exists);
	void truncate(int db);
	void close();
	void flush();
	void enumerate(int db, KeyDataEnumFunc ef);
	void search(int db, const QByteArray& key, KeyDataEnumFunc ef);
	int allkeys(int db, KeyEnumFunc ef);
    void dump(int db, QDataStream &out);
    DbCursor cursor(int db);

	DbTrx beginRead(const char* name = nullptr) {return begin(false, name);}
	DbTrx beginWrite(const char* name = nullptr) {return begin(true, name);}

	int seq(int index);

	Q_INVOKABLE void printStat(int db = 0);
protected:
	DbTrx begin(bool write, const char* name = nullptr);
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
