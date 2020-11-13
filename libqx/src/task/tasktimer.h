#ifndef QX_TASK_TASKTIMER_H
#define QX_TASK_TASKTIMER_H

#include "taskcontrol.h"
#include "../utils.h"

namespace qx {
namespace task {

class LIBQX_EXPORT TaskControlBase : public TaskControl
{
public:
	void setInterface(TaskInterface* ti)  Q_DECL_OVERRIDE {m_ti = ti;}
	void start();
	void stop();
	void addNumber(qint64 n) Q_DECL_OVERRIDE;
	void setRemaining(qint64 n) Q_DECL_OVERRIDE;
	void setAlready(qint64 n) Q_DECL_OVERRIDE {m_already = n;}
	void setProgress(qint64 bytesReceived, qint64 bytesTotal) Q_DECL_OVERRIDE;

	void setStatus(const QString& str) Q_DECL_OVERRIDE {m_status = str;}
	void setFinished(const QString& status) Q_DECL_OVERRIDE;
	void setError(const QString& err) Q_DECL_OVERRIDE;

	int number() const {return m_num;}
	QString toString() const;

	void print();

	virtual void updateProgress(qint64 value, qint64 total) {}
protected:
	TaskInterface* m_ti = nullptr;
	RateTimer _timer;
	qint64 m_num = 0;
	qint64 m_already = 0;
	qint64 m_total = 0;
	QString m_status;
};

class LIBQX_EXPORT TaskTimer : public TaskControlBase
{
	using Super = TaskControlBase;
public:
	//void setFinished(const QString& status) Q_DECL_OVERRIDE;
	//void setError(const QString& err) Q_DECL_OVERRIDE;
	void updateProgress(qint64 value, qint64 total) Q_DECL_OVERRIDE;
	QString toString() const;
};

class LIBQX_EXPORT TaskCalcByte : public TaskControlBase
{
	using Super = TaskControlBase;
public:
	//void addNumber(int n) Q_DECL_OVERRIDE;

	void updateProgress(qint64 value, qint64 total) Q_DECL_OVERRIDE;
};

/*class LIBQX_EXPORT TaskJobs : public TaskControlBase
{
	using Super = TaskControlBase;
public:
	void start() {_timer.start();}
	void stop() {_timer.stop();}

	void addNumber(int n) Q_DECL_OVERRIDE;
	void setRemaining(int n) Q_DECL_OVERRIDE {m_remaining = n;}
	void setStatus(const QString& str) Q_DECL_OVERRIDE {m_status = str;}
	void setAlready(qint64 n) Q_DECL_OVERRIDE {m_already = n;}
	void setProgress(qint64 bytesReceived, qint64 bytesTotal) Q_DECL_OVERRIDE;

	void setFinished(const QString& status) Q_DECL_OVERRIDE;
	void setError(const QString& err) Q_DECL_OVERRIDE;

	int number() const {return m_num;}

	QString toString() const;
private:
	RateTimer _timer;
	int m_num = 0;
	qint64 m_already = 0;
	QString m_status;
	int m_remaining = 0;
};*/

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKTIMER_H
