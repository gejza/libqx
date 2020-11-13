#ifndef QX_TASK_TASKCONTROL_H
#define QX_TASK_TASKCONTROL_H

#include "../libqx_global.h"
#include <Qt>

namespace qx {
namespace task {

class TaskInterface;

class LIBQX_EXPORT TaskControl
{
public:
	virtual ~TaskControl() = default;
	virtual void setInterface(TaskInterface* ti) = 0;

	virtual void addNumber(qint64 n) = 0;
	virtual void setRemaining(qint64 n) = 0;
	virtual void setAlready(qint64 n) = 0;
	virtual void setProgress(qint64 bytesReceived, qint64 bytesTotal) = 0;

	virtual void setStatus(const QString& str) = 0;
	virtual void setFinished(const QString& status) = 0;
	virtual void setError(const QString& err) = 0;
};



} // namespace task
} // namespace qx

#endif // QX_TASK_TASKCONTROL_H
