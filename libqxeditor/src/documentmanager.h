#ifndef QX_EDITOR_DOCUMENTMANAGER_H
#define QX_EDITOR_DOCUMENTMANAGER_H

#include "libqxeditor_global.h"
#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QTabBar)
QT_FORWARD_DECLARE_CLASS(QStackedWidget)
QT_FORWARD_DECLARE_CLASS(QUndoGroup)
QT_FORWARD_DECLARE_CLASS(QFileSystemWatcher)

namespace qx {
namespace editor {

class Document;
class Editor;
class FileChangedWarning;

class LIBQXEDITOR_EXPORT DocumentManager : public QWidget
{
    Q_OBJECT
    using Super = QWidget;
public:
    explicit DocumentManager(QWidget *parent = nullptr);

    void addEditor(Editor *editor);

    Document *currentDocument() const;
    void addDocument(Document *document);

    void setDocumentIndex(int index);

    void reloadCurrentDocument();
    void hideChangedWarning();

    Q_SIGNAL void currentEditorChanged(Editor *editor);
    Q_SIGNAL void currentDocumentChanged(Document *document);
protected:
    void updateLabels();
    void currentIndexChanged();
private:
    QTabBar *m_tabs = nullptr;
    FileChangedWarning *m_changedFilewarning = nullptr;
    QStackedWidget *m_widgets = nullptr;
    QUndoGroup *m_undoGroup = nullptr;
    QFileSystemWatcher *m_watcher = nullptr;
    QList<Document*> m_docs;
    QList<Editor*> m_editors;
};

}
} // namespace qx

#endif // QX_EDITOR_DOCUMENTMANAGER_H
