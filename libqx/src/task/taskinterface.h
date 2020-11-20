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

	TaskInterface();
	~TaskInterface();

	//void setTaskControl(TaskControl* tc);
	void reportStage(const QString& str) {setStatus(str);}
	void reportFinish() {setFinished("");}
	void setProgressRange(qint64 total);
	void reportProgressValueQ(qint64 n, qint64 remain);
	void reportProgressValueF(qint64 n, qint64 remain);
	void reportProgressBytes(qint64 n) {addNumber(n);}

	void start();
	void stop();
	void cancel();

	bool isCanceled() const {return m_state == State::Canceled;}
	void setAlready(qint64 n) {m_already = n;}
	void setProgress(qint64 bytesReceived, qint64 bytesTotal);

	const RateTimer& rate() const {return _timer;}
	QString status() const {return m_status;}
	void setStatus(const QString& str) {m_status = str;}
	void setFinished(const QString& status);
	void setError(const QString& err);

	void processEvents();

	int number() const {return m_num;}
	int total() const {return m_total;}
	int remain() const {return m_remain;}
	QString toString() const;

	void print();
	void post_updateProgress();

	void connectOutputInterface(TaskCallOutInterface *i);
	void disconnectOutputInterface(TaskCallOutInterface *i);

	mutable QAtomicInt ref = 0;
	void addref();
	void deref();
protected:
	void addNumber(qint64 n);
	void setRemaining(qint64 n);

//protected:
	TaskControl::State m_state = TaskControl::State::NoState;
	RateTimer _timer;
	qint64 m_num = 0;
	qint64 m_already = 0;
	qint64 m_total = 0;
	qint64 m_remain = 0;
	QString m_status;
	QList<TaskCallOutInterface*> m_conn;
};

class TaskCallOutInterface
{
public:
	virtual ~TaskCallOutInterface() = default;
	virtual void updateProgress() = 0;
	//virtual void postCallOutEvent(const QFutureCallOutEvent &) = 0;
	virtual void callOutInterfaceDisconnected() {}
};

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKINTERFACE_H
