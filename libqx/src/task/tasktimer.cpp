#include "tasktimer.h"
#include "../io/printout.h"

namespace qx {
namespace task {

void TaskTimer::addNumber(int n)
{
	 _timer.addNumbers(n);
	 m_num += n;
	 if (m_remaining) {
		 io::PrintOut::global().writeProgress(m_status, m_num, m_remaining);
	 }
}

QString TaskTimer::toString() const
{
	return QString("time: %1, num: %2, rate: %3")
			.arg(qx::Utils::msecsToString(_timer.msecTotal())).arg(m_num)
			.arg(qx::Utils::fileSizeToString(_timer.ratio(1000)));
}

} // namespace task
} // namespace qx
