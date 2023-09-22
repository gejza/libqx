#ifndef QX_STATS_H
#define QX_STATS_H

#include "libqx_global.h"

#include <QElapsedTimer>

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

class LIBQX_EXPORT ExecDurationCounter
{
public:
    ExecDurationCounter(int warningTime, const char* fnc_name, int maxCount = 20)
        : _fncName(fnc_name), _warningTime(warningTime), _maxCount(maxCount) {}

    void addTime(qint64 ms);
protected:
    const char* _fncName = nullptr;
    int _warningTime = 0;
    int _maxCount = 20;
    uint _count = 0;
    qint64 _totalTime = 0;
};


class LIBQX_EXPORT ExecDurationTimer
{
public:
    ExecDurationTimer(ExecDurationCounter* cnt);
    ~ExecDurationTimer();
    void start() {_timer.start();}
    void stop();
protected:
    QElapsedTimer _timer;
    ExecDurationCounter* _cnt = nullptr;
};

} // namespace qx

#endif // QX_STATS_H
