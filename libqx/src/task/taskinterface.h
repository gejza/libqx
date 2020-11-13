#ifndef QX_TASK_TASKINTERFACE_H
#define QX_TASK_TASKINTERFACE_H

#include "../libqx_global.h"
#include <Qt>

namespace qx {
namespace task {

class TaskControl;

class LIBQX_EXPORT TaskInterface
{
public:
	TaskInterface(TaskControl* tc);
	virtual ~TaskInterface();

	void setTaskControl(TaskControl* tc);

	virtual void start() = 0;
	virtual void stop() = 0;
//	virtual void addNumber(int n) = 0;
//	virtual void setRemaining(int n) = 0;
//	virtual void setStatus(const QString& str) = 0;
//	virtual void setAlready(qint64 n) = 0;
//	virtual void setProgress(qint64 bytesReceived, qint64 bytesTotal) = 0;

//	virtual void setFinished(const QString& status) = 0;
//	virtual void setError(const QString& err) = 0;

protected:
	TaskControl* m_tc = nullptr;
};

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKINTERFACE_H
