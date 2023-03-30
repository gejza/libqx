#ifndef QX_ABSTRACTTOOL_H
#define QX_ABSTRACTTOOL_H

#include "libqxeditor_global.h"
#include <QIcon>
#include <QKeySequence>
#include <QObject>

class QKeyEvent;

namespace qx {

class LIBQXEDITOR_EXPORT AbstractTool : public QObject
{
    Q_OBJECT
public:
    /**
     * Constructs an abstract tool with the given \a name and \a icon.
     */
    AbstractTool(const QString &name,
                 const QIcon &icon,
                 const QKeySequence &shortcut,
                 QObject *parent = 0);

    virtual ~AbstractTool() {}

    QString name() const { return mName; }
    void setName(const QString &name) { mName = name; }

    QIcon icon() const { return mIcon; }
    void setIcon(const QIcon &icon) { mIcon = icon; }

    QKeySequence shortcut() const { return mShortcut; }
    void setShortcut(const QKeySequence &shortcut) { mShortcut = shortcut; }

    QString statusInfo() const { return mStatusInfo; }
    void setStatusInfo(const QString &statusInfo);

    bool isEnabled() const { return mEnabled; }
    void setEnabled(bool enabled);

    /**
     * Activates this tool. If the tool plans to add any items to the scene, it
     * probably wants to do it here.
     */
    //virtual void activate(MapScene *scene) = 0;

    /**
     * Deactivates this tool. Should do any necessary cleanup to make sure the
     * tool is no longer active.
     */
    //virtual void deactivate(MapScene *scene) = 0;

    //virtual void keyPressed(QKeyEvent *);

    /**
     * Called when the mouse entered the scene. This is usually an appropriate
     * time to make a hover item visible.
     */
    //virtual void mouseEntered() = 0;

    /**
     * Called when the mouse left the scene.
     */
    //virtual void mouseLeft() = 0;

    /**
     * Called when the mouse cursor moves in the scene.
     */
    //virtual void mouseMoved(const QPointF &pos,
    //						Qt::KeyboardModifiers modifiers) = 0;

    /**
     * Called when a mouse button is pressed on the scene.
     */
    //virtual void mousePressed(QGraphicsSceneMouseEvent *event) = 0;

    /**
     * Called when a mouse button is released on the scene.
     */
    //virtual void mouseReleased(QGraphicsSceneMouseEvent *event) = 0;

    /**
     * Called when the user presses or releases a modifier key resulting
     * in a change of modifier status, and when the tool is enabled with
     * a modifier key pressed.
     */
    //virtual void modifiersChanged(Qt::KeyboardModifiers) {}

    /**
     * Called when the application language changed.
     */
    //virtual void languageChanged() = 0;

public slots:
    //void setMapDocument(MapDocument *mapDocument);

protected:
    /**
     * Can be used to respond to the map document changing.
     */
    //virtual void mapDocumentChanged(MapDocument *oldDocument,
    //								MapDocument *newDocument)
    //{
    //	Q_UNUSED(oldDocument)
    //	Q_UNUSED(newDocument)
    //}

    //MapDocument *mapDocument() const { return mMapDocument; }

protected slots:
    /**
     * By default, this function is called after the current map has changed
     * and when the current layer changes. It can be overridden to implement
     * custom logic for when the tool should be enabled.
     *
     * The default implementation enables tools when a map document is set.
     */
    //virtual void updateEnabledState();

signals:
    void statusInfoChanged(const QString &statusInfo);
    void enabledChanged(bool enabled);

private:
    QString mName;
    QIcon mIcon;
    QKeySequence mShortcut;
    QString mStatusInfo;
    bool mEnabled;

    //MapDocument *mMapDocument;
};

} // namespace qx

#endif // QX_ABSTRACTTOOL_H
