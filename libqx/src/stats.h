#ifndef QX_STATS_H
#define QX_STATS_H

#include "libqx_global.h"

namespace qx {

class LIBQX_EXPORT Stats
{
public:
	enum {
		S_DbPut = 100,
		S_DbGet,
		S_DbMiss,
		S_DbRem,
		S_DbBeginTrx,
		S_DbCommitTrx,
		S_DbAbortTrx,

		S_User = 10000,
	};
	Stats();
	virtual ~Stats() = default;
	virtual void event(int evid, int param = 0, qint64 td = 0) = 0;
};

} // namespace qx

#endif // QX_STATS_H
