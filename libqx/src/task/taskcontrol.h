#ifndef QX_TASK_TASKCONTROL_H
#define QX_TASK_TASKCONTROL_H

#include "../libqx_global.h"
#include <QExplicitlySharedDataPointer>
#include <Qt>

namespace qx {
namespace task {

class TaskInterface;

class LIBQX_EXPORT TaskControl
{
public:
	enum class State {
		NoState   = 0x00,
		Running   = 0x01,
		Started   = 0x02,
		Finished  = 0x04,
		Canceled  = 0x08,
		Paused    = 0x10,
		Throttled = 0x20
	};

//	virtual ~TaskControl() = default;

//	virtual void processEvents() = 0;
//	virtual bool isCanceled() const = 0;

//	virtual void addNumber(qint64 n) = 0;
//	virtual void setRemaining(qint64 n) = 0;
//	virtual void setAlready(qint64 n) = 0;
//	virtual void setProgress(qint64 bytesReceived, qint64 bytesTotal) = 0;

//	virtual void setStatus(const QString& str) = 0;
//	virtual void setFinished(const QString& status) = 0;
//	virtual void setError(const QString& err) = 0;

	TaskInterface* iface() {return _ti.data();}
protected:
	QExplicitlySharedDataPointer<TaskInterface> _ti;
};

class LIBQX_EXPORT TaskControlBase : public TaskControl
{
public:
	//~TaskControlBase();
	void start();
	void stop();
	void cancel();

	void setInterface(TaskInterface* ti);
//	bool isCanceled() const Q_DECL_OVERRIDE {return m_state == State::Canceled;}
//	void addNumber(qint64 n) Q_DECL_OVERRIDE;
//	void setRemaining(qint64 n) Q_DECL_OVERRIDE;
//	void setAlready(qint64 n) Q_DECL_OVERRIDE {m_already = n;}
//	void setProgress(qint64 bytesReceived, qint64 bytesTotal) Q_DECL_OVERRIDE;

//	void setStatus(const QString& str) Q_DECL_OVERRIDE {m_status = str;}
//	void setFinished(const QString& status) Q_DECL_OVERRIDE;
//	void setError(const QString& err) Q_DECL_OVERRIDE;

//	void processEvents() Q_DECL_OVERRIDE;

	int number() const;
//	QString toString() const;

//	void print();

//	virtual void updateProgress(qint64 value, qint64 total) {}
//protected:
//	QExplicitlySharedDataPointer<TaskInterface> _ti;
	//TaskInterface* m_ti = nullptr;
};

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKCONTROL_H
