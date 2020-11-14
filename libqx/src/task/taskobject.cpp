#include "taskobject.h"

namespace qx {
namespace task {

TaskObject::TaskObject(TaskInterface *ti, QObject *parent)
	: Super(parent)
{
	m_task.setInterface(ti);
	m_task.iface()->connectOutputInterface(this);
}

TaskObject::~TaskObject()
{
	m_task.iface()->disconnectOutputInterface(this);
}

void TaskObject::cancel()
{
	m_task.cancel();
}

void TaskObject::updateProgress(qint64 value, qint64 total)
{
	emit progressUpdate(value);
}

} // namespace task
} // namespace qt
