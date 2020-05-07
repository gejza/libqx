#ifndef QXWIDGETS_DIALOG_RESOURCESELECTDIALOG_H
#define QXWIDGETS_DIALOG_RESOURCESELECTDIALOG_H

#include "../libqxwidgets_global.h"
#include <QDialog>

class QTreeWidgetItem;
class QDir;

namespace qx {
namespace dialog {


namespace Ui {
class ResourceSelectDialog;
}

class LIBQXWIDGETS_EXPORT ResourceSelectDialog : public QDialog
{
	Q_OBJECT

public:
	explicit ResourceSelectDialog(QWidget *parent = nullptr);
	~ResourceSelectDialog();

	void reload();
	QTreeWidgetItem* loadDir(const QString& path);
	void loadImages(const QString& path);
	QString filePath() const;

	static QString selectResource(QWidget* parent);
protected:
	enum { ItemPathRole = Qt::UserRole, };
	void changeEvent(QEvent *e);
	void updateActions();

	QImage loadImage(const QString& path);
private:
	Ui::ResourceSelectDialog *ui;
};

} // namespace dialog
} // namespace qx

#endif // QXWIDGETS_DIALOG_RESOURCESELECTDIALOG_H
