#ifndef QX_TASK_TASKTIMER_H
#define QX_TASK_TASKTIMER_H

#include "taskcontrol.h"
#include "../utils.h"

namespace qx {
namespace task {

class LIBQX_EXPORT TaskTimer : public TaskControl
{
public:
	void start() {_timer.start();}
	void stop() {_timer.stop();}
	void addNumber(int n) Q_DECL_OVERRIDE;
	void setRemaining(int n) Q_DECL_OVERRIDE {m_remaining = n;}
	void setStatus(const QString& str) Q_DECL_OVERRIDE {m_status = str;}

	int number() const {return m_num;}

	QString toString() const;
private:
	RateTimer _timer;
	int m_num = 0;
	QString m_status;
	int m_remaining;
};

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKTIMER_H
