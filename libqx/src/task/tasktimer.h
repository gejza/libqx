#ifndef QX_TASK_TASKTIMER_H
#define QX_TASK_TASKTIMER_H

#include "taskcontrol.h"
#include "taskinterface.h"
#include "../utils.h"

namespace qx {
namespace task {

class LIBQX_EXPORT TaskTimer : public TaskControlBase, public TaskCallOutInterface
{
	using Super = TaskControlBase;
public:
	~TaskTimer();
	void setInterface(TaskInterface* ti);
	TaskInterface* iface();
	//void setFinished(const QString& status) Q_DECL_OVERRIDE;
	//void setError(const QString& err) Q_DECL_OVERRIDE;
	void updateProgress(qint64 value, qint64 total) Q_DECL_OVERRIDE;
	QString toString() const;
};

/*



class LIBQX_EXPORT TaskCalcByte : public TaskControlBase
{
	using Super = TaskControlBase;
public:
	//void addNumber(int n) Q_DECL_OVERRIDE;

	void updateProgress(qint64 value, qint64 total) Q_DECL_OVERRIDE;
};

*/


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
