#ifndef QX_DB_DBENVPRIVATE_H
#define QX_DB_DBENVPRIVATE_H

#include <QLatin1String>
#include <QMap>
#include <QLoggingCategory>
#include <db.h>

namespace qx {
class Stats;
namespace db {

class DbEnv;

class DbEnvPrivate
{
	Q_DECLARE_PUBLIC(DbEnv);
public:
	struct Db {
		QLatin1String name;
		DB* db = nullptr;
		uint flags = 0;
		DBTYPE btype = DB_BTREE;
		u_int32_t oflags = DB_CREATE;
	};

	struct Seq {
		DB_SEQUENCE* seq = nullptr;
		QLatin1String key;
		int dbindex = 0;
		db_seq_t start = 0;
	};

	void init();
	DB* db(int idx);
	QLatin1String dbName(int idx) const;
	DB_SEQUENCE* seq(int idx);

	DB_TXN* pushTxn(DB_TXN* txn);
	void popTxn(DB_TXN* txn);

#ifdef Q_OS_MAC
    static void msgcall_fn(const DB_ENV *dbenv, const char *msg, const char*);
#else
	static void msgcall_fn(const DB_ENV *dbenv, const char *msg);
#endif
	static void feedback_fn(DB_ENV *dbenv, int opcode, int percent);
	static void errcall_fn(const DB_ENV *dbenv, const char *errpfx, const char *msg);
	static int yield_fn(u_long sec, u_long usecs);

	DB_ENV* m_env = nullptr;
	bool enable_trx = false;
	QMap<int, Db> dbs;
	QMap<int, Seq> _seq;
	DB_TXN* _txn = nullptr;
	Stats* stats = nullptr;

	DbEnv* q_ptr = nullptr;
};

void showError(int errn, const char *file, int line, const char *function);

} // namespace db
} // namespace qx

Q_DECLARE_LOGGING_CATEGORY(logDb);

#define dbDebug() qCDebug(logDb)
#define dbInfo() qCInfo(logDb)
#define dbWarning() qCWarning(logDb)
#define dbCritical() qCCritical(logDb)

#define throwError(n) do { \
	showError(n, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC);\
	throw DbException(n, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC); \
} while (0)

#define CHECK_RET(n) if (n != 0) { throwError(n); }
#define CHECK_RET2(n) if (n != 0) { showError(n, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC); }

#endif // QX_DB_DBENVPRIVATE_H
