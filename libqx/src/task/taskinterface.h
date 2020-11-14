#ifndef QX_TASK_TASKINTERFACE_H
#define QX_TASK_TASKINTERFACE_H

#include "../libqx_global.h"
#include <Qt>
#include "taskcontrol.h"
#include "../utils.h"

namespace qx {
namespace task {

class TaskControl;
class TaskCallOutInterface;

class LIBQX_EXPORT TaskInterface
{
protected:

	using State = TaskControl::State;
public:
	TaskInterface() = default;
	~TaskInterface();

	//void setTaskControl(TaskControl* tc);

	void start();
	void stop();
	void cancel();

	bool isCanceled() const {return m_state == State::Canceled;}
	void addNumber(qint64 n);
	void setRemaining(qint64 n);
	void setAlready(qint64 n) {m_already = n;}
	void setProgress(qint64 bytesReceived, qint64 bytesTotal);

	void setStatus(const QString& str) {m_status = str;}
	void setFinished(const QString& status);
	void setError(const QString& err);

	void processEvents();

	int number() const {return m_num;}
	QString toString() const;

	void print();
	void updateProgress(qint64 value, qint64 total);

	void connectOutputInterface(TaskCallOutInterface *i);
	void disconnectOutputInterface(TaskCallOutInterface *i);

	mutable QAtomicInt ref = 0;
	void addref();
	void deref();

//protected:
	TaskControl::State m_state = TaskControl::State::NoState;
	RateTimer _timer;
	qint64 m_num = 0;
	qint64 m_already = 0;
	qint64 m_total = 0;
	QString m_status;
	QList<TaskCallOutInterface*> m_conn;
};

class TaskCallOutInterface
{
public:
	virtual ~TaskCallOutInterface() = default;
	virtual void updateProgress(qint64 value, qint64 total) = 0;
	//virtual void postCallOutEvent(const QFutureCallOutEvent &) = 0;
	virtual void callOutInterfaceDisconnected() {}
};

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKINTERFACE_H
