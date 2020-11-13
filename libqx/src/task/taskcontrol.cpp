#include "taskcontrol.h"
#include "taskinterface.h"

namespace qx {
namespace task {

void TaskControlBase::start()
{
	_ti->start();
}

void TaskControlBase::stop()
{
	_ti->stop();
}

void TaskControlBase::cancel()
{
	_ti->cancel();
}

void TaskControlBase::setInterface(TaskInterface *ti)
{
	_ti = ti;
}

int TaskControlBase::number() const
{
	return _ti->number();
}

} // namespace task
} // namespace qx
