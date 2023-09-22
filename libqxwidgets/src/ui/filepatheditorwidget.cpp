#include "filepatheditorwidget.h"

#include <QCompleter>
#include <QFileDialog>
#include <QFileSystemModel>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QToolButton>

namespace qx {
namespace ui {

FilePathEditorWidget::FilePathEditorWidget(QWidget *parent)
    : Super(parent)
{
    auto* horizontalLayout = new QHBoxLayout(this);
    horizontalLayout->setContentsMargins(0, 0, 0, 0);
    m_edit = new QLineEdit(this);
    horizontalLayout->addWidget(m_edit);

    auto* btnSelect = new QToolButton(this);
    btnSelect->setIcon(QIcon::fromTheme("folder-open"));
    btnSelect->setText(".");
    horizontalLayout->addWidget(btnSelect);

    connect(m_edit, &QLineEdit::textChanged, this, &FilePathEditorWidget::pathChanged);
    connect(btnSelect, &QToolButton::clicked, this, &FilePathEditorWidget::onSelect);

    QCompleter *completer = new QCompleter(this);
    completer->setModel(new QFileSystemModel(completer));
    m_edit->setCompleter(completer);
}

QString FilePathEditorWidget::path() const
{
    return m_edit->text();
}

void FilePathEditorWidget::setPath(const QString &path)
{
    m_edit->setText(path);
}

void FilePathEditorWidget::onSelect()
{
    QString p = QFileDialog::getExistingDirectory(this, tr("Open dir"), path());
    if (!p.isEmpty()) {
        setPath(p);
    }
}

} // namespace ui
} // namespace qx
