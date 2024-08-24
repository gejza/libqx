#ifndef QX_EDITOR_EDITORWIDGETS_H
#define QX_EDITOR_EDITORWIDGETS_H

#include "libqxeditor_global.h"
#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QDialogButtonBox)

namespace qx {
namespace editor {

class LIBQXEDITOR_EXPORT FileChangedWarning : public QWidget
{
    Q_OBJECT

public:
    explicit FileChangedWarning(QWidget *parent = nullptr);

signals:
    void reload();
    void ignore();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QLabel *mLabel;
    QDialogButtonBox *mButtons;
};

} // namespace editor
} // namespace qx

#endif // QX_EDITOR_EDITORWIDGETS_H
