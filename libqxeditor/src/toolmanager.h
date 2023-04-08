#ifndef QX_TOOLMANAGER_H
#define QX_TOOLMANAGER_H

#include "libqxeditor_global.h"
#include <QObject>

class QAction;
class QActionGroup;

namespace qx {

class AbstractTool;

class LIBQXEDITOR_EXPORT ToolManager : public QObject
{
    Q_OBJECT
public:
    explicit ToolManager(QObject *parent = 0);
    /**
     * Registers a new tool. The tool manager does not take ownership over the
     * tool.
     *
     * @return The action for activating the tool.
     */
    QAction *registerTool(AbstractTool *tool);

    Q_SIGNAL void selectedToolChanged(qx::AbstractTool *tool);

    /**
     * Emitted when the status information of the current tool changed.
     * @see AbstractTool::setStatusInfo()
     */
    Q_SIGNAL void statusInfoChanged(const QString &info);
private slots:
    void actionTriggered(QAction *action);
private:
    Q_DISABLE_COPY(ToolManager)

    void setSelectedTool(AbstractTool *tool);

    QActionGroup *mActionGroup;
    AbstractTool *mSelectedTool = nullptr;
};

}

#endif // QX_TOOLMANAGER_H
