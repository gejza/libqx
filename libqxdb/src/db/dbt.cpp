#include "dbt.h"

namespace qx {
namespace db {

QBT::QBT(const QByteArray &key) {
	memset(this, 0, sizeof(DBT));
	data = (void*)key.constData();
	size = key.size();
}

void BulkT::init(int count)
{
#if 0
	memset(this, 0, sizeof(DBT));
	/*
	 * Allow each key/value pair to use twice the size of the data to be
	 * inserted. This gives space for the bookkeeping fields required by
	 * DB_MULTIPLE_WRITE() and DB_MULTIPLE_WRITE(). A simple one megabyte
	 * buffer is suitable for most applications.
	 */
	ulen = (u_int32_t)count * 2 * (sizeof(u_int32_t) + DATALEN);
	/* Round the size up to be a multiple of 1024. */
	ulen += 1024 - (ulen % 1024);
	/*
	 * In order to use a bulk DBT for get() calls, it must be at least as
	 * large as the database's pages. Make sure that it as least 64KB, the
	 * maximum database page size.
	 */
	if (ulen < DB_MAXIMUM_PAGESIZE)
		ulen = DB_MAXIMUM_PAGESIZE;
	flags = DB_DBT_USERMEM | DB_DBT_BULK;
	if ((data = malloc(ulen)) == NULL) {
		//printf("bulk_dbt_init: malloc(%u) failed: %s",
		//	(unsigned)bulk->ulen, strerror(errno));
		//return (errno);
	}
	memset(data, 0, ulen);
#endif
	DB_MULTIPLE_WRITE_INIT(_ptr, this);
}

void BulkT::append(const void *kp, int kl, const void *dp, int dl)
{
	DB_MULTIPLE_KEY_WRITE_NEXT(_ptr, this, kp, kl, dp, dl);

}

void BulkT::append(const QByteArray &k, const QByteArray &d)
{
	append(k.data(), k.size(), d.data(), d.size());
}

} // namespace db
} // namespace qx
