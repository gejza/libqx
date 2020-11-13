#ifndef QX_TASK_TASKOBJECT_H
#define QX_TASK_TASKOBJECT_H

#include "taskinterface.h"
#include "taskcontrol.h"
#include <QObject>

namespace qx {
namespace task {

class LIBQX_EXPORT TaskObject : public QObject, public TaskCallOutInterface
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit TaskObject(TaskInterface* ti, QObject *parent = nullptr);
	~TaskObject() Q_DECL_OVERRIDE;

	Q_SIGNAL void progressUpdate(qint64 v);

	void cancel();
protected:
	void updateProgress(qint64 value, qint64 total) Q_DECL_OVERRIDE;
private:
	TaskControlBase m_task;
};

} // namespace task
} // namespace qt

#endif // QX_TASK_TASKOBJECT_H
