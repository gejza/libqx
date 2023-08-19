#ifndef QX_DIALOG_ABOUTPLUGINSDIALOG_H
#define QX_DIALOG_ABOUTPLUGINSDIALOG_H

#include "../libqxwidgets_global.h"
#include <QDialog>
#include <QIcon>

QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QPushButton)
QT_FORWARD_DECLARE_CLASS(QTreeWidget)
QT_FORWARD_DECLARE_CLASS(QTreeWidgetItem)

namespace qx {
namespace dialog {

class LIBQXWIDGETS_EXPORT AboutPluginsDialog : public QDialog
{
    Q_OBJECT

    using Super = QDialog;
public:
    AboutPluginsDialog(QWidget *parent = nullptr);

private:
    void populateTreeWidget(QObject *plugin, const QString &text);

    QLabel *label = nullptr;
    QTreeWidget *treeWidget = nullptr;
    QPushButton *okButton = nullptr;
    QIcon interfaceIcon;
    QIcon featureIcon;
};


} // namespace dialog
} // namespace qx

#endif // QX_DIALOG_ABOUTPLUGINSDIALOG_H
