#include "tasktimer.h"
#include "taskinterface.h"
#include "../io/printout.h"
#include "../string/format.h"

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
	return "";
}

void TaskTimer::updateProgress()
{
	static int tt = 0;
	if (++tt % 10 != 0) {
		return;
	}
	io::LineBlockList lb;
	lb.addString(_ti->status()).setBackgroundColor(Qt::green).setMargin(2);
    lb.addString(string::msecsToString(_ti->rate().msecTotal())).setMargin(2);
	lb.addString(QString(" %1 ").arg((int)_ti->rate().ratio())).setMargin(2);
	lb.addString(QString("[%1/%2]").arg(_ti->number()).arg(_ti->remain())).setMargin(2);
    lb.addString(QString(" %1 ").arg(string::msecsToString(_ti->rate().estimate(_ti->remain())))).setMargin(2);
	if (_ti->total() > 0) {
		lb.addProgress(_ti->number(), _ti->total(), 0).setMargin(1);;
	}
	io::PrintOut::global().setStatusLine(lb);
}

/*
void TaskCalcByte::updateProgress(qint64 curr, qint64 total)
{
	io::PrintOut::global().writeProgressSize(toString(), m_already+curr, m_already+total, m_already);
}

*/


} // namespace task
} // namespace qx
