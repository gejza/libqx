#include "taskinterface.h"
#include "taskcontrol.h"

namespace qx {
namespace task {

TaskInterface::TaskInterface(TaskControl *tc)
{
	setTaskControl(tc);
}

TaskInterface::~TaskInterface()
{
	setTaskControl(nullptr);
}

void TaskInterface::setTaskControl(TaskControl *tc)
{
	if (tc != m_tc) {
		if (m_tc) {
			m_tc->setInterface(nullptr);
		}
		m_tc = tc;
		if (tc) {
			tc->setInterface(this);
		}
	}
}



} // namespace task
} // namespace qx
