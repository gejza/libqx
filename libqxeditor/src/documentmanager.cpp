#include "documentmanager.h"
#include "document.h"
#include "editor.h"
#include "editorwidgets.h"

#include <QStackedWidget>
#include <QTabBar>
#include <QUndoGroup>
#include <QVBoxLayout>

namespace qx {
namespace editor {

namespace {
QString tabName(const Document *document)
{
    return document->isModified() ? QString("*") + document->name() : document->name();
}

Editor* findEditorWithHighestScore(const QList<Editor*>& editors, const Document* document) {
    if (editors.isEmpty()) {
        return nullptr;
    }
    auto maxElement = std::max_element(editors.begin(), editors.end(),
                                       [document](Editor* a, Editor* b) {
                                           return a->documentEditScore(document) < b->documentEditScore(document);
                                       });

    return *maxElement;  // Vrací ukazatel na Editor s nejvyšším skóre
}
} // namespace


DocumentManager::DocumentManager(QWidget *parent)
    : Super{parent}, m_undoGroup(new QUndoGroup(this))
{
    // Vytvoření tab baru
    m_tabs = new QTabBar(this);
    m_tabs->setDocumentMode(true);

    // Vytvoření stacked widgetu
    m_widgets = new QStackedWidget(this);

    // Propojení změny záložky s přepínáním obsahu ve stacked widgetu
    //connect(m_tabs, &QTabBar::currentChanged, this, &DocumentManager::setDocumentIndex);
    connect(m_tabs, &QTabBar::currentChanged, this, &DocumentManager::currentIndexChanged);

    m_changedFilewarning = new FileChangedWarning(this);
    connect(m_changedFilewarning, &FileChangedWarning::reload, this, &DocumentManager::reloadCurrentDocument);
    connect(m_changedFilewarning, &FileChangedWarning::ignore, this, &DocumentManager::hideChangedWarning);

    // Layout pro zobrazení tab baru a stacked widgetu
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_tabs);
    layout->addWidget(m_changedFilewarning);
    layout->addWidget(m_widgets);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
}

void DocumentManager::addEditor(Editor *editor)
{
    m_editors.append(editor);
    m_widgets->addWidget(editor->editorWidget());
}

Document *DocumentManager::currentDocument() const
{
    int index = m_tabs->currentIndex();
    return index >= 0 && index < m_docs.size() ? m_docs.at(index) : nullptr;
}

void DocumentManager::addDocument(Document *document)
{
    m_docs.append(document);
    m_tabs->addTab(tabName(document));
    m_tabs->setTabToolTip(m_tabs->count(), document->toolTip());
    connect(document, &Document::nameChanged, this, &DocumentManager::updateLabels);
    connect(document, &Document::isModifiedChanged, this, &DocumentManager::updateLabels);
}

void DocumentManager::reloadCurrentDocument()
{
    if (currentDocument()) {
        currentDocument()->reload();
        m_changedFilewarning->setVisible(false);
    }
}

void DocumentManager::hideChangedWarning()
{
    currentDocument()->setChangedOnDisk(false);
    m_changedFilewarning->setVisible(false);
}

void DocumentManager::updateLabels()
{
    for (int i = 0; i < m_docs.size(); ++i) {
        m_tabs->setTabText(i, tabName(m_docs.at(i)));
        m_tabs->setTabToolTip(i, m_docs.at(i)->toolTip());
    }
}

void DocumentManager::currentIndexChanged()
{
    auto document = currentDocument();
    Editor *editor = nullptr;
    bool changed = false;

    if (document) {
        editor = findEditorWithHighestScore(m_editors, document);
        //editor = mEditorForType.value(document->type());
        //changed = isDocumentChangedOnDisk(document);
    }

    QWidget *editorWidget = nullptr; // mNoEditorWidget;

    if (editor) {
        editor->setCurrentDocument(document);
        editorWidget = editor->editorWidget();
    }

    if (m_widgets->currentWidget() != editorWidget) {
        m_widgets->setCurrentWidget(editorWidget);
        emit currentEditorChanged(editor);
    }

    //mFileChangedWarning->setVisible(changed);

    //mBrokenLinksModel->setDocument(document);

    emit currentDocumentChanged(document);
}

} // namespace editor
} // namespace qx
