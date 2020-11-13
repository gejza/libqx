#include "tasktimer.h"
#include "taskinterface.h"
#include "../io/printout.h"

namespace qx {
namespace task {

TaskTimer::~TaskTimer()
{
	if (_ti) {
		_ti->disconnectOutputInterface(this);
	}
}

void TaskTimer::setInterface(TaskInterface *ti)
{
	if (_ti) {
		_ti->disconnectOutputInterface(this);
	}
	_ti = ti;
	if (_ti) {
		_ti->connectOutputInterface(this);
	}
}

TaskInterface *TaskTimer::iface()
{
	if (!_ti) {
		setInterface(new TaskInterface);
	}
	return _ti.data();
}

QString TaskTimer::toString() const
{
	return QString("time: %1, num: %2, rate: %3")
			.arg(qx::Utils::msecsToString(_ti->_timer.msecTotal())).arg(_ti->m_num)
			.arg(qx::Utils::fileSizeToString(_ti->_timer.ratio(1000)));
}

void TaskTimer::updateProgress(qint64 value, qint64 total)
{
	io::PrintOut::global().writeProgress(toString(), value, total);
}

/*
void TaskCalcByte::updateProgress(qint64 curr, qint64 total)
{
	io::PrintOut::global().writeProgressSize(toString(), m_already+curr, m_already+total, m_already);
}

*/


} // namespace task
} // namespace qx
