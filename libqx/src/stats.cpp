#include "stats.h"
#include "assert.h"
#include "string/format.h"
#include "utils.h"

namespace qx {

namespace {
QX_CATEGORY ("qx.stats");
}

Stats::Stats()
{

}

/*


ExecDurationTimer::~ExecDurationTimer() {

}

void ExecDurationTimer::stop()
{

}

void ExecDurationCounter::addTime(qint64 ms)
{
    if (_warningTime && ms > (_warningTime*1000)) {
        qWarning() << "Function " << _fncName << "exec too long" << string::nsecsToString(ms);
    }
    _totalTime += ms;
    _count++;
    if (_count >= _maxCount) {
        qInfo() << "Function " << _fncName << "avg duration"
                << string::avgToString(_count, _totalTime, string::TimeUnit::NanoSeconds)
                << string::nsecsToString(_totalTime)
                << _count;
        _totalTime = 0;
        _count = 0;
    }
}*/

} // namespace qx
