#ifndef QX_DIALOG_SELECTITEMDIALOG_H
#define QX_DIALOG_SELECTITEMDIALOG_H

#include "../libqxwidgets_global.h"
#include <QDialog>
#include <QVariant>

class QComboBox;

namespace qx {
namespace dialog {

class LIBQXWIDGETS_EXPORT SelectItemDialog : public QDialog
{
	Q_OBJECT
	using Super = QDialog;
public:
	explicit SelectItemDialog(QWidget *parent = nullptr);
	void addItem(const QString &text, const QVariant &userData = QVariant());
    void addItems(const QStringList& items);
	QVariant currData() const;
	QComboBox* combo = nullptr;
};

} // namespace dialog
} // namespace qx

#endif // QX_DIALOG_SELECTITEMDIALOG_H
