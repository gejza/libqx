#include "dbenv.h"

#include <qx/log.h>

#include <QFileInfo>
#include <QElapsedTimer>
#include <db.h>
#include <cstring>

#include <qx/io/printout.h>

Q_LOGGING_CATEGORY(logDb,"qx.db", QtWarningMsg)

#define dbDebug() qCDebug(logDb)
#define dbInfo() qCInfo(logDb)
#define dbWarning() qCWarning(logDb)
#define dbCritical() qCCritical(logDb)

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

#define throwError(n) do { \
	showError(n, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC);\
	throw DbException(n, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC); \
} while (0)

#define CHECK_RET(n) if (n != 0) { throwError(n); }
#define CHECK_RET2(n) if (n != 0) { showError(n, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC); }

struct QBT : public DBT
{
	QBT(const QByteArray &key) {
		memset(this, 0, sizeof(DBT));
		data = (void*)key.constData();
		size = key.size();
	}
};

template<int SIZE>
struct BBT : public DBT
{
	BBT() {
		memset(this, 0, sizeof(DBT));
		data = buff;
		ulen = sizeof(buff);
		flags = DB_DBT_USERMEM;
	}
	void append(const QByteArray &b) {
		Q_ASSERT(b.size() <= SIZE);
		memcpy(data, b.constData(), b.size());
		size = b.size();
	}
	bool startsWith(const QByteArray &b) const {
		return b.isEmpty() ||
			((uint)b.size() <= size && std::memcmp(data, b.constData(), b.size()) == 0);
	}
	QByteArray toByteArray() const {
		Q_ASSERT(size <= ulen);
		return QByteArray::fromStdString(std::string(static_cast<const char*>(data), size));
	}

	operator QByteArray() const {
		return toByteArray();
	}
private:
	char buff[SIZE];
};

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
	BBT<2048> data;
	DBC* cp = nullptr;
	int dbnum = -1;
};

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

		int n_put = 0;
		qint64 t_put = 0;
		int n_get = 0;
		int n_rem = 0;
		int n_miss = 0;

		void printStat();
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

	static void msgcall_fn(const DB_ENV *dbenv, const char *msg);
	static void feedback_fn(DB_ENV *dbenv, int opcode, int percent);
	static void errcall_fn(const DB_ENV *dbenv, const char *errpfx, const char *msg);
	static int yield_fn(u_long sec, u_long usecs);

	DB_ENV* m_env = nullptr;
	//DB* m_fs = nullptr;
	//DB* m_paths = nullptr;
	//int m_numops = 0;
	bool enable_trx = false;
	QMap<int, Db> dbs;
	QMap<int, Seq> _seq;
	DB_TXN* _txn = nullptr;
	int _num_puts = 0;
	int _num_trx = 0;

	DbEnv* q_ptr = nullptr;
};

void DbEnvPrivate::init()
{
	dbInfo() << "Open databases" << DB_VERSION_FULL_STRING;
	int ret = db_env_set_func_yield(yield_fn);
	CHECK_RET(ret);
	ret = db_env_create(&m_env, 0);
	CHECK_RET(ret);
	m_env->app_private = this;
	m_env->set_errcall(m_env, errcall_fn);
	m_env->set_msgcall(m_env, msgcall_fn);
	ret = m_env->set_feedback(m_env, feedback_fn);
	CHECK_RET(ret);
	ret = m_env->log_set_config(m_env, DB_LOG_AUTO_REMOVE, 1);
	CHECK_RET(ret);
}

DB *DbEnvPrivate::db(int idx)
{
	//Q_Q(DbEnv);
	if (!dbs.contains(idx)) {
		dbCritical() << "Db with id" << idx << "is not registered";
		return nullptr;
	}
	if (!dbs[idx].db) {
		dbInfo() << "Open database" << dbs[idx].name;
		int ret = db_create(&dbs[idx].db, m_env, 0);
		CHECK_RET(ret);
		if (dbs[idx].flags) {
			ret = dbs[idx].db->set_flags(dbs[idx].db, dbs[idx].flags);
			CHECK_RET(ret);
		}
		ret = dbs[idx].db->open(dbs[idx].db, NULL, dbs[idx].name.data(), nullptr, dbs[idx].btype, dbs[idx].oflags, 0);
		CHECK_RET(ret);
		//u_int32_t gb;
		//u_int32_t bsp;
		//int nc;
		//ret = dbs[idx].db->get_cachesize(dbs[idx].db, &gb, &bsp, &nc);
		//CHECK_RET(ret);
		//dbInfo() << "Cache gigabytes of memory" << gb << "additional bytes" << bsp << "number of caches" << nc;
	}
	return dbs[idx].db;
}

QLatin1String DbEnvPrivate::dbName(int idx) const
{
	if (!dbs.contains(idx)) {
		dbCritical() << "Db with id" << idx << "is not registered";
		return QLatin1String("<invalid>");
	}
	return dbs[idx].name;
}

DB_SEQUENCE *DbEnvPrivate::seq(int idx)
{
	if (!_seq.contains(idx)) {
		dbCritical() << "Seq with id" << idx << "is not registered";
		return nullptr;
	}
	if (!_seq[idx].seq) {
		dbInfo() << "Open seqence" << dbs[idx].name;
		DB* d = db(_seq[idx].dbindex);
		if (!d) {
			return nullptr;
		}
		int ret = db_sequence_create(&_seq[idx].seq, d, 0);
		CHECK_RET(ret);
		if (_seq[idx].start) {
			ret = _seq[idx].seq->initial_value(_seq[idx].seq, _seq[idx].start);
			CHECK_RET(ret);
		}
		QBT k(QByteArray::fromRawData(_seq[idx].key.data(), _seq[idx].key.size()));
		ret = _seq[idx].seq->open(_seq[idx].seq, NULL, &k, DB_CREATE);
		CHECK_RET(ret);
	}
	return _seq[idx].seq;
}

DB_TXN *DbEnvPrivate::pushTxn(DB_TXN *txn)
{
	std::swap(_txn, txn);
	return txn;
}

void DbEnvPrivate::popTxn(DB_TXN *txn)
{
	_txn =txn;
}

void DbEnvPrivate::msgcall_fn(const DB_ENV *dbenv, const char *msg)
{
	Q_UNUSED(dbenv);
	dbInfo() << "msgcall:" << msg;
}

void DbEnvPrivate::feedback_fn(DB_ENV *dbenv, int opcode, int percent)
{
	Q_UNUSED(dbenv);
	// opcode
	// DB_UPGRADE
	// DB_VERIFY
	if (percent % 40 == 0)
	io::PrintOut::global().writeProgress(opcode == DB_RECOVER ? "recover" : QString::number(opcode), percent, 100);
	//dbWarning() << "feedback:" << opcode << percent;
}

void DbEnvPrivate::errcall_fn(const DB_ENV *dbenv, const char *errpfx, const char *msg)
{
	Q_UNUSED(dbenv);
	const char* pfx = errpfx ? errpfx : "";
	dbWarning() << "errcall" << pfx << ": " << msg << static_cast<DbEnvPrivate*>(dbenv->app_private)->_num_puts << static_cast<DbEnvPrivate*>(dbenv->app_private)->_num_trx;
}

int DbEnvPrivate::yield_fn(u_long sec, u_long usecs)
{
	dbWarning() << "yield" << sec << usecs;
	return 0;
}

DbEnv::DbEnv(bool enable_trx, QObject *parent)
	: Super(parent), d_ptr(new DbEnvPrivate)
{
	d_ptr->q_ptr = this;
	d_ptr->init();
	d_ptr->enable_trx = enable_trx;
}

DbEnv::~DbEnv()
{
	for (auto it=d_ptr->dbs.begin();it != d_ptr->dbs.end();++it) {
		it->printStat();
	}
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

QByteArray DbEnv::get(int db, const QByteArray &key, bool req, bool for_write)
{
	dbDebug() << "Get from db" << db << key;
	Q_D(DbEnv);
	QBT kk(key);
	BBT<1024*1024> dd;
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	int r2 = _db->get(_db, d->_txn, &kk, &dd, for_write ? DB_RMW : DB_READ_UNCOMMITTED);
	if (r2 == DB_NOTFOUND) {
		d->dbs[db].n_miss++;
	}
	else {
		d->dbs[db].n_get++;
	}
	if (!req && r2 == DB_NOTFOUND) {
		return QByteArray();
	}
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
	d->_num_puts++;
	int ret = _db->put(_db, d->_txn, &k, &v, no_dup ? DB_OVERWRITE_DUP:0);
	d->dbs[db].t_put+=tt.elapsed();
	if (tt.hasExpired(5)) {
		dbWarning() << "Putting to database " << d->dbs[db].name << "too long" << tt.elapsed() << key;
	}
	if (ret != DB_KEYEXIST) {
		CHECK_RET(ret);
	}
	d->dbs[db].n_put++;
}

void DbEnv::rem(int db, const QByteArray &key, bool exists)
{
	Q_D(DbEnv);
	dbInfo() << "Delete" << key << "from" << d->dbName(db);
	QBT k(key);
	DB* _db = d->db(db);
	Q_CHECK_PTR(_db);
	int ret = _db->del(_db, d->_txn, &k, 0);
	if (ret == DB_NOTFOUND) {
		d->dbs[db].n_miss++;
	}
	else {
		d->dbs[db].n_rem++;
	}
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
	while ((ret = cursorp->get(cursorp, &key, &data, DB_NEXT)) == 0) {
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
	while ((ret = cursorp->get(cursorp, &key2, &data, f)) == 0) {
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
	while ((ret = cursorp->get(cursorp, &key, &data, DB_NEXT)) == 0) {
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
	d->_num_puts = 0;
	d->_num_trx++;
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

void DbCursor::free()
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
	CHECK_RET(ret);
	txn = nullptr;
	_env->popTxn(prev);
}

void DbTrxPrivate::abort() {
	dbDebug() << "Abort transaction" << (qintptr)txn << txn->id(txn);
	Q_ASSERT_X(txn != nullptr, "transaction", "already processed");
	int ret = txn->abort(txn);
	CHECK_RET(ret);
	txn = nullptr;
	_env->popTxn(prev);
}

void DbEnvPrivate::Db::printStat()
{
	//if (n_get || n_miss || n_put) {
	int rate = n_put ? t_put / n_put : -1;
	dbWarning() << "Db:" << this->name << "get:" << n_get << " put:" << n_put << " miss:" << n_miss << "put/ms" << rate;
	//}
}

} // namespace db
} // namespace qx
