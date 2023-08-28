#include "dbenvprivate.h"
#include "dbenv.h"
#include "dbt.h"

#include <qx/io/printout.h>

namespace qx {
namespace db {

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
	ret = m_env->set_verbose(m_env, DB_VERB_RECOVERY, 1);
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

#ifdef Q_OS_MAC
void DbEnvPrivate::msgcall_fn(const DB_ENV *dbenv, const char *msg, const char*)
#else
void DbEnvPrivate::msgcall_fn(const DB_ENV *dbenv, const char *msg)
#endif
{
	Q_UNUSED(dbenv);
	dbInfo() << "msgcall:" << msg;
}

void DbEnvPrivate::feedback_fn(DB_ENV *dbenv, int opcode, int percent)
{
	Q_UNUSED(dbenv);
	static int last = 120;
	if (percent == last) {
		return;
	}
	// opcode
	// DB_UPGRADE
	// DB_VERIFY
	io::PrintOut::global().writeProgress(opcode == DB_RECOVER ? "recover" : QString::number(opcode), percent, 100);
	last = percent;
}

void DbEnvPrivate::errcall_fn(const DB_ENV *dbenv, const char *errpfx, const char *msg)
{
	Q_UNUSED(dbenv);
	const char* pfx = errpfx ? errpfx : "";
	dbWarning() << "errcall" << pfx << ": " << msg;
}

int DbEnvPrivate::yield_fn(u_long sec, u_long usecs)
{
	dbWarning() << "yield" << sec << usecs;
	return 0;
}

} // namespace db
} // namespace qx
