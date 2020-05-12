#ifndef QXWIDGETS_DIALOG_SETTINGSDIALOG_H
#define QXWIDGETS_DIALOG_SETTINGSDIALOG_H

#include "../libqxwidgets_global.h"
#include <QDialog>

class QListWidget;
class QStackedWidget;

namespace qx {
namespace ui {
class SettingsPanel;
}
namespace dialog {

class LIBQXWIDGETS_EXPORT SettingsDialog : public QDialog
{
	Q_OBJECT
	using Super = QDialog;
public:
	explicit SettingsDialog(QWidget *parent = nullptr);
	~SettingsDialog();
	void addSettingsPanel(ui::SettingsPanel* panel);
private slots:
	// Saves settings into global configuration.
	void saveSettings();
	void applySettings();
	void cancelSettings();
protected:
	void changeEvent(QEvent *e);
private:
	QListWidget *m_listSettings;
	QStackedWidget *m_stackedSettings;
	QPushButton* m_btnApply;
	QList<ui::SettingsPanel*> m_panels;
};

} // namespace dialog
} // namespace qx

#endif // QXWIDGETS_DIALOG_SETTINGSDIALOG_H
