#include "tasktimer.h"
#include "taskinterface.h"
#include "../io/printout.h"

namespace qx {
namespace task {

void TaskControlBase::start()
{
	_timer.start();
	if (m_ti) {
		m_ti->start();
	}
}

void TaskControlBase::stop()
{
	if (m_ti) {
		m_ti->stop();
	}
	_timer.stop();
}

void TaskControlBase::addNumber(qint64 n)
{
	Q_ASSERT(n >= 0);
	_timer.addNumbers(n);
	m_num += n;
	if (m_total) {
		updateProgress(m_num, m_total);
	}
}

void TaskControlBase::setRemaining(qint64 n)
{
	Q_ASSERT(n >= 0);
	m_total = n + m_num;
	if (m_total) {
		updateProgress(m_num, m_total);
	}
}

void TaskControlBase::setProgress(qint64 value, qint64 total)
{
	m_total = total;
	addNumber(value-m_num);
}

void TaskControlBase::setFinished(const QString &status)
{
	qInfo() << "Task finished" << status;
	m_status = status;
}

void TaskControlBase::setError(const QString &err)
{
	qWarning() << "Task error" << err;
	m_status = err;
}

QString TaskControlBase::toString() const
{
	return QString("%1 %2").arg(m_status).arg(qx::Utils::fileSizeToString(_timer.ratio(1000)));
}

void TaskControlBase::print()
{
	io::PrintOut::global().writeProgressSize(toString(), m_already+m_num, m_already+m_total, m_already);
	io::PrintOut::global().finishPrompt();
}

void TaskTimer::updateProgress(qint64 value, qint64 total)
{
	io::PrintOut::global().writeProgress(toString() /*m_status*/, value, total);
}

QString TaskTimer::toString() const
{
	return QString("time: %1, num: %2, rate: %3")
			.arg(qx::Utils::msecsToString(_timer.msecTotal())).arg(m_num)
			.arg(qx::Utils::fileSizeToString(_timer.ratio(1000)));
}

void TaskCalcByte::updateProgress(qint64 curr, qint64 total)
{
	io::PrintOut::global().writeProgressSize(toString(), m_already+curr, m_already+total, m_already);
}




} // namespace task
} // namespace qx
