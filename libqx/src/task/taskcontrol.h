#ifndef QX_TASK_TASKCONTROL_H
#define QX_TASK_TASKCONTROL_H

#include "../libqx_global.h"
#include <Qt>

namespace qx {
namespace task {

class LIBQX_EXPORT TaskControl
{
public:
	virtual ~TaskControl() = default;
	virtual void addNumber(int n) = 0;
	virtual void setRemaining(int n) = 0;
	virtual void setStatus(const QString& str) = 0;
};

} // namespace task
} // namespace qx

#endif // QX_TASK_TASKCONTROL_H
