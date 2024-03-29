#ifndef QX_STATS_H
#define QX_STATS_H

#include "assert.h"
#include "libqx_global.h"
#include "string/format.h"
#include "utils/time.h"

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

template<typename T>
class AvgCounter
{
public:
    void add(T n)
    {
        _cnt++;
        _tot += n;
    }
    qint64 count() const { return _cnt; }
    T avg() const { return _cnt ? T(_tot / _cnt) : T::zero(); }
    void reset()
    {
        _cnt = 0;
        _tot = T::zero();
    }

    void debug(QDebug &dbg) const
    {
        //QDebugStateSaver saver(dbg);
        dbg.nospace() << "Avg: " << string::durationToString(avg()) << "(" << _cnt << ", "
                      << string::durationToString(_tot) << ")";
    }

protected:
    qint64 _cnt = 0;
    T _tot = T::zero();
};

template<typename TT>
class LIBQX_EXPORT ExecDurationCounter
{
public:
    ExecDurationCounter(TT warningTime, const char *fnc_name, int maxCount = 20)
        : _fncName(fnc_name)
        , _warningTime(warningTime)
        , _maxCount(maxCount)
    {}

    void addTime(TT ms)
    {
        if ((_warningTime > TT::zero()) && (ms > _warningTime)) {
            qWarning() << "Function " << _fncName << "exec too long"
                       << string::durationToString(ms);
        }
        _cnt.add(ms);
        if (_cnt.count() >= _maxCount) {
            qInfo() << "Function " << _fncName << "avg duration" << _cnt;
            //<< string::avgToString(_count, _totalTime, string::TimeUnit::NanoSeconds)
            //<< string::nsecsToString(_totalTime) << _count;
            _cnt.reset();
        }
    }

protected:
    const char* _fncName = nullptr;
    TT _warningTime = 0;
    int _maxCount = 20;
    AvgCounter<TT> _cnt;
};

template<typename TT>
class LIBQX_EXPORT ExecDurationTimer
{
public:
    using Counter = ExecDurationCounter<TT>;
    ExecDurationTimer(Counter *cnt)
        : _cnt(cnt)
    {
        start();
    }
    ~ExecDurationTimer()
    {
        if (_timer.isValid()) {
            stop();
        }
    }
    void start() {_timer.start();}
    void stop()
    {
        QX_ASSERT2(_timer.isValid());
        _cnt->addTime(utils::fromTimer<TT>(_timer));
        _timer.invalidate();
    }

protected:
    QElapsedTimer _timer;
    Counter *_cnt = nullptr;
};

} // namespace qx

template<typename T>
QDebug operator<<(QDebug dbg, const qx::AvgCounter<T> &ctx)
{
    QDebugStateSaver saver(dbg);
    ctx.debug(dbg);
    return dbg;
}

#endif // QX_STATS_H
