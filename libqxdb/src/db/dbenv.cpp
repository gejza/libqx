#include "dbenv.h"
#include "dbenvprivate.h"
#include "dbt.h"

#include <qx/log.h>
#include <qx/stats.h>
#include <qx/io/printout.h>

#include <QFileInfo>
#include <QElapsedTimer>

Q_LOGGING_CATEGORY(logDb, "qx.db", QtInfoMsg)

#  define dbWarning2(file, line, func) \
	for (bool qt_category_enabled = logDb().isWarningEnabled(); qt_category_enabled; qt_category_enabled = false) \
		QMessageLogger(file, line, func, logDb().categoryName()).warning()

namespace qx {
namespace db {

DbException::DbException(int errn, const char *file, int line, const char *function)
	: Super(db_strerror(errn), file, line, function), err(errn)
{

}

void showError(int errn, const char *file, int line, const char *function)
{
	dbWarning2(file, line, function) << "db error:" << db_strerror(errn);
}

//QByteArray baFromData(const DBT& d)
//{
//	return QByteArray((const char*)d.data, d.size);
//}



class DbTrxPrivate
{
public:
	DbTrxPrivate(DbEnvPrivate* env, DB_TXN * t);
	~DbTrxPrivate() {
		if (txn) {
			dbWarning() << "Unclosed transaction, aborting";
			abort();
		}
	}
	void commit();
	void abort();
	DbEnvPrivate* _env = nullptr;
	DB_TXN* txn = nullptr;
	DB_TXN* prev = nullptr;
};

class DbCursorPrivate
{
public:
	DbCursorPrivate(DBC * c) : cp(c) {
		dbInfo() << "Create cursor" << (qintptr)cp;
	}
	~DbCursorPrivate() {
		if (cp) {
			dbInfo() << "Closing cursor" << (qintptr)cp;
			int ret = cp->close(cp);
			CHECK_RET2(ret);
		}
	}
	int get(u_int32_t f) {
		Q_CHECK_PTR(cp);
		return cp->get(cp, &key, &data, f);
	}
	BBT<1024> key;
	BBT<1024*2048> data;
	DBC* cp = nullptr;
	int dbnum = -1;
};


DbEnv::DbEnv(bool enable_trx, QObject *parent)
	: Super(parent), d_ptr(new DbEnvPrivate)
{
	d_ptr->q_ptr = this;
	d_ptr->init();
	d_ptr->enable_trx = enable_trx;
}

DbEnv::~DbEnv()
{
	dbInfo() << "Destroy db";
	close();
}

bool DbEnv::open(const QString &path)
{
	Q_D(DbEnv);
	int v1=0,v2=0,v3=0;
	db_version(&v1,&v2,&v3);
	dbInfo() << "Open database env" << path << QString("ver=%1.%2.%3").arg(v1).arg(v2).arg(v3);
	int fl = DB_CREATE | DB_INIT_MPOOL;
	if (d->enable_trx) {
		fl |= DB_INIT_LOCK | DB_INIT_LOG | DB_INIT_TXN | DB_RECOVER;
		int ret = d->m_env->set_lk_detect(d->m_env, DB_LOCK_MINWRITE);
		CHECK_RET(ret);
	}
	int ret = d->m_env->open(d->m_env, path.toLatin1().constData(), fl, 0);
	io::PrintOut::global().clearPrompt(); //TODO
	CHECK_RET(ret)
	return ret == 0;
}

void DbEnv::registerDb(int index, const char* name, DbType type, bool enable_dup)
{
	Q_D(DbEnv);
	d->dbs[index].name = QLatin1String(name);
	//if (d->enable_trx) {
		d->dbs[index].oflags |= DB_AUTO_COMMIT|DB_READ_UNCOMMITTED;
	//}
	if (enable_dup) {
		d->dbs[index].flags = DB_DUP|DB_DUPSORT;
	}
	if (type == DbType::Hash) {
		d->dbs[index].btype = DB_HASH;
	}
}

void DbEnv::registerSequence(int index, int db, const char *key, int start)
{
	Q_D(DbEnv);
	d->_seq[index].dbindex = db;
	d->_seq[index].key = QLatin1String(key);
	d->_seq[index].start = start;
}

void DbEnv::setStats(Stats *stats)
{
	Q_D(DbEnv);
	d->stats = stats;
}

QByteArray DbEnv::get(int db, const QByteArray &key, bool req, bool for_write)
{
	dbDebug() << "Get from db" << db << key;
	Q_D(DbEnv);
	QBT kk(key);
	BBT<2*1024*1024> dd; // TODO
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	int r2 = _db->get(_db, d->_txn, &kk, &dd, for_write ? DB_RMW : DB_READ_UNCOMMITTED);
	if (d->stats) d->stats->event(r2 == DB_NOTFOUND ? Stats::S_DbMiss : Stats::S_DbGet, db);
	if (!req && r2 == DB_NOTFOUND) {
		return QByteArray();
	}
//	if (r2 == DB_BUFFER_SMALL) {
//		dbWarning() << "Read small buffer from" << db << key << dd.size;
//	}
	CHECK_RET(r2);
	return dd;
}

void DbEnv::put(int db, const QByteArray &key, const QByteArray &val, bool no_dup)
{
	Q_D(DbEnv);
	dbDebug() << "Put" << key << "to " << d->dbName(db) << "with" << val.size();
	QBT k(key), v(val);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	QElapsedTimer tt;
	tt.start();
	int ret = _db->put(_db, d->_txn, &k, &v, no_dup ? DB_OVERWRITE_DUP:0);
	if (d->stats) d->stats->event(Stats::S_DbPut, db, tt.nsecsElapsed());
	if (tt.hasExpired(5)) {
		dbWarning() << "Putting to database " << d->dbs[db].name << "too long" << tt.elapsed() << key;
	}
	if (ret != DB_KEYEXIST) {
		CHECK_RET(ret);
	}
}

void DbEnv::rem(int db, const QByteArray &key, bool exists)
{
	Q_D(DbEnv);
	dbInfo() << "Delete" << key << "from" << d->dbName(db);
	QBT k(key);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	int ret = _db->del(_db, d->_txn, &k, 0);
	if (d->stats) d->stats->event(ret == DB_NOTFOUND ? Stats::S_DbMiss:Stats::S_DbRem, db);
	if (ret == DB_NOTFOUND && !exists) {
		return;
	}
	CHECK_RET(ret);
}

void DbEnv::truncate(int db)
{
	Q_D(DbEnv);
	dbInfo() << "Truncate" << d->dbName(db);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	u_int32_t cnt = 0;
	int ret = _db->truncate(_db, d->_txn, &cnt, 0);
	CHECK_RET(ret);
	dbInfo() << "Truncated" << cnt << "records from" << d->dbName(db);
}

void DbEnv::close()
{
	Q_D(DbEnv);
	for (auto it=d->_seq.begin();it != d->_seq.end();++it) {
		if (it->seq) {
			dbInfo() << "Close sequence" << it->key;
			int ret = it->seq->close(it->seq, 0);
			it->seq = nullptr;
			CHECK_RET(ret);
		}
	}
	for (auto it=d->dbs.begin();it != d->dbs.end();++it) {
		if (it->db) {
			dbInfo() << "Close database" << it->name;
			int ret = it->db->close(it->db, 0);
			it->db = nullptr;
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

template<typename T>
int get_from_cursor(DBC* cursorp, DBT* key, T* data, u_int32_t flags) {
	int ret = cursorp->get(cursorp, key, data, flags);
	if (ret == DB_BUFFER_SMALL) {
		data->resize(data->size);
		ret = cursorp->get(cursorp, key, data, flags);
	}
	return ret;
}

void DbEnv::enumerate(int db, DbEnv::KeyDataEnumFunc ef)
{
	Q_D(DbEnv);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	DBC *cursorp;
	int ret = _db->cursor(_db, d->_txn, &cursorp, 0);
	CHECK_RET(ret);
	BBT<1024> key;
	BBT<2048> data;
	// Iterate over the database, retrieving each record in turn.
	while ((ret = get_from_cursor(cursorp, &key, &data, DB_NEXT)) == 0) {
		// Do interesting things with the Dbts here.
		ef(key, data);
	}
	if (ret != DB_NOTFOUND) {
		_db->err(_db, ret, "Enumerate cursor return error");
	}
	cursorp->close(cursorp);
}

void DbEnv::search(int db, const QByteArray &key, DbEnv::KeyDataEnumFunc ef)
{
	Q_D(DbEnv);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	DBC *cursorp;
	int ret = _db->cursor(_db, d->_txn, &cursorp, 0);
	CHECK_RET(ret);
	BBT<1024> key2;
	BBT<2048> data;
	key2.append(key);
	// Iterate over the database, retrieving each record in turn.
	uint f = DB_SET_RANGE;
	while ((ret = get_from_cursor(cursorp, &key2, &data, f)) == 0) {
		if (!key2.startsWith(key)) {
			ret = DB_NOTFOUND;
			break;
		}
		// Do interesting things with the Dbts here.
		ef(key2, data);
		f = DB_NEXT;
	}
	if (ret != DB_NOTFOUND) {
		_db->err(_db, ret, "Enumerate cursor return error");
	}
	cursorp->close(cursorp);
}

int DbEnv::allkeys(int db, DbEnv::KeyEnumFunc ef)
{
	Q_D(DbEnv);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	DBC *cursorp;
	int ret = _db->cursor(_db, d->_txn, &cursorp, 0);
	CHECK_RET(ret);
	//QSet<QByteArray> aa;
	BBT<1024> key;
	BBT<2048> data;
	QByteArray last;
	// Iterate over the database, retrieving each record in turn.
	int cnt = 0;
	// zaznam vetsi nez buffer by jinak vypis ukoncil a zbytek by "zmizel"
	while ((ret = get_from_cursor(cursorp, &key, &data, DB_NEXT)) == 0) {
		cnt++;
		// Do interesting things with the Dbts here.
		QByteArray k = key.toByteArray();
		if (k != last) {
			ef(k);
			last = k;
		}
	}
	dbInfo() << "Count of keys is" << cnt;
	if (ret != DB_NOTFOUND) {
		_db->err(_db, ret, "Enumerate cursor return error");
    }
    cursorp->close(cursorp);
    return cnt;
}

void DbEnv::dump(int db, QDataStream &out)
{
    Q_D(DbEnv);
    DB *_db = d->db(db);
    Q_CHECK_PTR(_db);
    DBC *cursorp;
    int ret = _db->cursor(_db, d->_txn, &cursorp, 0);
    CHECK_RET(ret);
    //QSet<QByteArray> aa;
    BBT<1024> key;
    BBT<2048> data;
    // Iterate over the database, retrieving each record in turn.
    int cnt = 0;
    // zaznam vetsi nez buffer by jinak vypis ukoncil a zbytek by "zmizel"
	while ((ret = get_from_cursor(cursorp, &key, &data, DB_NEXT)) == 0) {
        cnt++;
        // Do interesting things with the Dbts here.
        out << key.toByteArray();
        out << data.toByteArray();
    }
    dbInfo() << "Dumped of keys is" << cnt;
    if (ret != DB_NOTFOUND) {
        _db->err(_db, ret, "Enumerate cursor return error");
    }
    cursorp->close(cursorp);
}

DbCursor DbEnv::cursor(int db)
{
	Q_D(DbEnv);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	DBC *cursorp;
	int ret = _db->cursor(_db, d->_txn, &cursorp, 0);
	CHECK_RET(ret);
	auto* cp = new DbCursorPrivate(cursorp);
	cp->dbnum = db;
	return DbCursor(cp);
}

DbTrx DbEnv::begin(bool write, const char *name)
{
	Q_D(DbEnv);
	DB_TXN* txn;
	uint fl = DB_READ_UNCOMMITTED;
	if (write) {
		fl |= DB_TXN_BULK;
	}
	int ret = d->m_env->txn_begin(d->m_env, d->_txn, &txn, fl);
	CHECK_RET(ret);
	if (name) {
		txn->set_name(txn, name);
	}
	if (d->stats) d->stats->event(Stats::S_DbBeginTrx);
	dbDebug() << "Create trx" << (qintptr)txn << txn->id(txn) << name;
	auto* t = new DbTrxPrivate(d, txn);
	return DbTrx(t);
}

int DbEnv::seq(int index)
{
	Q_D(DbEnv);
	DB_SEQUENCE* s = d->seq(index);
	Q_CHECK_PTR(s);
	db_seq_t ss = 0;
	int ret = s->get(s, d->_txn, 1, &ss, 0);
	CHECK_RET(ret);
	return ss;
}

void DbEnv::printStat(int db)
{
	Q_D(DbEnv);
	if (db == 0) {
		int ret = d->m_env->stat_print(d->m_env, DB_STAT_ALL);
		CHECK_RET(ret);
		return;
	}

	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	_db->stat_print(_db, DB_STAT_ALL);
	d->m_env->txn_stat_print(d->m_env, DB_STAT_ALL);
}

DbCursor::DbCursor()
{

}

DbCursor::DbCursor(DbCursorPrivate *priv)
{
	d_ptr.reset(priv);
}

DbCursor &DbCursor::operator=(DbCursor &&o)
{
	qSwap(d_ptr, o.d_ptr);
	return *this;
}

bool DbCursor::next()
{
	Q_D(DbCursor);
	int ret = d->get(DB_NEXT);
	if (ret == 0) {
		return true;
	}
	if (ret != DB_NOTFOUND) {
		dbWarning() << "Cursor return error";
		d->cp->dbp->err(d->cp->dbp, ret, "Enumerate cursor return error");
	}
	d_ptr.clear();
	return false;
}

QByteArray DbCursor::key() const
{
	return d_ptr->key;
}

QByteArray DbCursor::value() const
{
	return d_ptr->data;
}

void DbCursor::close()
{
	d_ptr.reset();
}

DbTrx::DbTrx()
{

}

DbTrx::DbTrx(DbTrxPrivate *priv)
{
	d_ptr.reset(priv);
}

void DbTrx::commit()
{
	d_ptr->commit();
}

void DbTrx::abort()
{
	d_ptr->abort();
}

DbTrxPrivate::DbTrxPrivate(DbEnvPrivate *env, DB_TXN *t) : _env(env), txn(t) {
	dbDebug() << "Create trx" << (qintptr)txn << t->id(t);
	prev = env->pushTxn(t);
}

void DbTrxPrivate::commit() {
	dbDebug() << "Commit transaction" << (qintptr)txn << txn->id(txn);
	Q_ASSERT_X(txn != nullptr, "transaction", "already processed");
	int ret = txn->commit(txn, 0);
	if (_env->stats) _env->stats->event(Stats::S_DbCommitTrx);
	CHECK_RET(ret);
	txn = nullptr;
	_env->popTxn(prev);
}

void DbTrxPrivate::abort() {
	dbDebug() << "Abort transaction" << (qintptr)txn << txn->id(txn);
	Q_ASSERT_X(txn != nullptr, "transaction", "already processed");
	int ret = txn->abort(txn);
	if (_env->stats) _env->stats->event(Stats::S_DbAbortTrx);
	CHECK_RET(ret);
	txn = nullptr;
	_env->popTxn(prev);
}

} // namespace db
} // namespace qx
