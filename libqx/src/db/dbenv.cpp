#include "dbenv.h"

#include "../log.h"

#include <QFileInfo>
#include <db.h>

Q_LOGGING_CATEGORY(logDb,"qx.db", QtInfoMsg)

#define dbInfo() qCInfo(logDb)
#define dbWarning() qCWarning(logDb)
#define dbCritical() qCCritical(logDb)

namespace qx {
namespace db {


void showError(int errn)
{
	dbWarning() << "db error:" << db_strerror(errn);
}

QByteArray baFromData(const DBT& d)
{
	return QByteArray((const char*)d.data, d.size);
}

#define CHECK_RET(n) if (n != 0) { showError(n); }

struct QBT : public DBT
{
	QBT(const QByteArray &key) {
		memset(this, 0, sizeof(DBT));
		data = (void*)key.constData();
		size = key.size();
	}
};

class DbEnvPrivate
{
public:
	struct Db {
		QLatin1String name;
		DB* db = nullptr;
	};

	void init();
	DB* db(int idx);

	DB_ENV* m_env = nullptr;
	//DB* m_fs = nullptr;
	//DB* m_paths = nullptr;
	//int m_numops = 0;
	QMap<int, Db> dbs;
};

void DbEnvPrivate::init()
{
	dbInfo() << "Open databases";
	int ret = db_env_create(&m_env, 0);
	CHECK_RET(ret);
}

DB *DbEnvPrivate::db(int idx)
{
	if (!dbs.contains(idx)) {
		dbCritical() << "Db with id" << idx << "is not registered";
		return nullptr;
	}
	if (!dbs[idx].db) {
		dbInfo() << "Open database" << dbs[idx].name;
		int ret = db_create(&dbs[idx].db, m_env, 0);
		CHECK_RET(ret);
		ret = dbs[idx].db->open(dbs[idx].db, NULL, dbs[idx].name.data(), nullptr, DB_BTREE, DB_CREATE, 0);
		CHECK_RET(ret);
	}
	return dbs[idx].db;
}

DbEnv::DbEnv()
	: d_ptr(new DbEnvPrivate)
{
	d_ptr->init();
}

DbEnv::~DbEnv()
{
	dbInfo() << "Destroy db";
}

void DbEnv::open(const QString &path)
{
	Q_D(DbEnv);
	int ret = d->m_env->open(d->m_env, path.toLatin1().constData(), DB_CREATE | DB_INIT_MPOOL, 0);
	CHECK_RET(ret)
	/*ret = db_create(&m_fs, m_env, 0);
	CHECK_RET(ret);
	ret = m_fs->open(m_fs, NULL, "my_db.db", nullptr, DB_BTREE, DB_CREATE, 0);
	CHECK_RET(ret);
	ret = db_create(&m_paths, m_env, 0);
	CHECK_RET(ret);
	ret = m_paths->open(m_paths, NULL, "index.db", NULL, DB_BTREE, DB_CREATE, 0);
	CHECK_RET(ret);
							*/
}

void DbEnv::addDb(int index, const char* name)
{
	Q_D(DbEnv);
	d->dbs[index].name = QLatin1String(name);
}

QByteArray DbEnv::get(int db, const QByteArray &key, bool req)
{
	Q_D(DbEnv);
	QByteArray ret;
	ret.resize(100*1024);
	QBT kk(key);
	DBT dd;
	memset(&dd, 0, sizeof(dd));
	dd.data = ret.data();
	dd.ulen = ret.size();
	dd.flags = DB_DBT_USERMEM;
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	int r2 = _db->get(_db, NULL, &kk, &dd, 0);
	if (!req && r2 == DB_NOTFOUND) {
		return QByteArray();
	}
	CHECK_RET(r2);
	ret.resize(dd.size);
	return ret;
}

void DbEnv::put(int db, const QByteArray &key, const QByteArray &val)
{
	Q_D(DbEnv);
	QBT k(key), v(val);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	int ret = _db->put(_db, nullptr, &k, &v, 0);
	CHECK_RET(ret);
}

void DbEnv::close()
{
	Q_D(DbEnv);
	for (int i=0;i < 2;++i) {
		if (d->dbs[i].db) {
			dbInfo() << "Close database" << d->dbs[i].name;
			int ret = d->dbs[i].db->close(d->dbs[i].db, 0);
			d->dbs[i].db = nullptr;
			CHECK_RET(ret);
		}
	}
	if (d->m_env) {
		dbInfo() << "Close database env";
		d->m_env->close(d->m_env, 0);
		d->m_env = nullptr;
	}
}

void DbEnv::flush()
{
	Q_D(DbEnv);
	for (int i=0;i < 2;++i) {
		if (d->dbs[i].db) {
			dbInfo() << "Flush database" << d->dbs[i].name;
			int ret = d->dbs[i].db->sync(d->dbs[i].db, 0);
			CHECK_RET(ret);
		}
	}
}

void DbEnv::enumerate(int db, DbEnv::KeyEnumFunc ef)
{
	Q_D(DbEnv);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	DBC *cursorp;
	int ret = _db->cursor(_db, nullptr, &cursorp, 0);
	CHECK_RET(ret);
	DBT key, data;
	char buff1[1024];
	char buff2[2048];
	memset(&key, 0 , sizeof(key));
	key.data = buff1;
	key.ulen = sizeof(buff1);
	key.flags = DB_DBT_USERMEM;
	memset(&data, 0, sizeof(data));
	data.data = buff2;
	data.ulen = sizeof(buff2);
	data.flags = DB_DBT_USERMEM;
	// Iterate over the database, retrieving each record in turn.
	while ((ret = cursorp->get(cursorp, &key, &data, DB_NEXT)) == 0) {
		// Do interesting things with the Dbts here.
		ef(baFromData(key), baFromData(data));
	}
	if (ret != DB_NOTFOUND) {
		_db->err(_db, ret, "Enumerate cursor return error");
	}
	cursorp->close(cursorp);
}

void DbEnv::printStat(int db)
{
	Q_D(DbEnv);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	_db->stat_print(_db, DB_STAT_ALL);
}

} // namespace db
} // namespace qx
