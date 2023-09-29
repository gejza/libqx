#ifndef QX_UI_FILEPATHEDITORWIDGET_H
#define QX_UI_FILEPATHEDITORWIDGET_H

#include "../libqxwidgets_global.h"
#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QLineEdit)

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT FilePathEditorWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged USER true)

    using Super = QWidget;
public:
    Q_INVOKABLE explicit FilePathEditorWidget(QWidget *parent = nullptr);

    QString path() const;
    void setPath(const QString& path);

    Q_SIGNAL void pathChanged(const QString& path);
protected:
    void onSelect();
private:
    QLineEdit *m_edit = nullptr;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_FILEPATHEDITORWIDGET_H
