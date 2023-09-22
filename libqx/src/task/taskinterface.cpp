#include "taskinterface.h"
#include "taskcontrol.h"
#include "../io/printout.h"
#include "../string/format.h"

#include <QDebug>

namespace qx {
namespace task {

TaskInterface::TaskInterface() : _timer(3000)
{

}

TaskInterface::~TaskInterface()
{
	qInfo() << "Delete task";
}

void TaskInterface::setProgressRange(qint64 total)
{
	m_total = total;
	m_num = 0;
}

void TaskInterface::reportProgressValueQ(qint64 n, qint64 remain)
{
	addNumber(n);
	m_total = number()+remain;
	m_remain = remain;
	post_updateProgress();
	processEvents();
}

void TaskInterface::reportProgressValueF(qint64 n, qint64 remain)
{
	addNumber(n);
	m_remain = remain;
	post_updateProgress();
	processEvents();
}

void TaskInterface::start()
{
	_timer.start();
	m_state = State::Running;
}

void TaskInterface::stop()
{
	m_state = State::Paused;
	_timer.stop();
}

void TaskInterface::cancel()
{
	m_state = State::Canceled;
	_timer.stop();
}

void TaskInterface::addNumber(qint64 n)
{
	Q_ASSERT(n >= 0);
	_timer.addNumbers(n);
	m_num += n;
}

void TaskInterface::setRemaining(qint64 n)
{
	Q_ASSERT(n >= 0);
	//m_total = n + m_num;
}

void TaskInterface::setProgress(qint64 value, qint64 total)
{
	m_total = total;
	addNumber(value-m_num);
}

void TaskInterface::setFinished(const QString &status)
{
	qInfo() << "Task finished" << status;
	m_status = status;
}

void TaskInterface::setError(const QString &err)
{
	qWarning() << "Task error" << err;
	m_status = err;
}

void TaskInterface::processEvents()
{
	QCoreApplication::processEvents();
}

QString TaskInterface::toString() const
{
    return QString("%1 %2").arg(m_status).arg(qx::string::fileSizeToString(_timer.ratio()));
}

void TaskInterface::print()
{
	io::PrintOut::global().writeProgressSize(toString(), m_already+m_num, m_already+m_total, m_already);
	io::PrintOut::global().finishPrompt();
}

void TaskInterface::post_updateProgress()
{
	for (int i = 0; i < m_conn.count(); ++i) {
		m_conn.at(i)->updateProgress();
	}
}

void TaskInterface::connectOutputInterface(TaskCallOutInterface *iface)
{
	/*QMutexLocker locker(&m_mutex);
	if (state.loadRelaxed() & QFutureInterfaceBase::Started) {
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::Started));
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::ProgressRange,
														m_progressMinimum,
														m_progressMaximum));
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::Progress,
														m_progressValue,
														m_progressText));
	}
	QtPrivate::ResultIteratorBase it = m_results.begin();
	while (it != m_results.end()) {
		const int begin = it.resultIndex();
		const int end = begin + it.batchSize();
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::ResultsReady,
														begin,
														end));
		it.batchedAdvance();
	}
	if (state.loadRelaxed() & QFutureInterfaceBase::Paused)
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::Paused));
	if (state.loadRelaxed() & QFutureInterfaceBase::Canceled)
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::Canceled));
	if (state.loadRelaxed() & QFutureInterfaceBase::Finished)
		interface->postCallOutEvent(QFutureCallOutEvent(QFutureCallOutEvent::Finished));
		*/
	//qInfo() << "Register interface" << typeid(*iface).name();
	m_conn.append(iface);
}

void TaskInterface::disconnectOutputInterface(TaskCallOutInterface *iface)
{
	//qInfo() << "Unregister interface" << typeid(*iface).name();
	//QMutexLocker lock(&m_mutex);
	const int index = m_conn.indexOf(iface);
	if (index == -1)
		return;
	m_conn.removeAt(index);
	iface->callOutInterfaceDisconnected();
}

void TaskInterface::addref()
{
	ref.ref();
}

void TaskInterface::deref()
{
	if (ref.deref()) delete this;
}

/*

TaskInterface2::TaskInterface2(TaskControl *tc)
{
	setTaskControl(tc);
}

TaskInterface2::~TaskInterface2()
{
	setTaskControl(nullptr);
}

void TaskInterface2::setTaskControl(TaskControl *tc)
{
	if (tc != m_tc) {
		if (m_tc) {
			m_tc->setInterface(nullptr);
		}
		m_tc = tc;
		if (tc) {
			tc->setInterface(this);
		}
	}
}

*/

} // namespace task
} // namespace qx
