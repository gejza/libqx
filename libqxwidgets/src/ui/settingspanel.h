#ifndef QXWIDGETS_UI_SETTINGSPANEL_H
#define QXWIDGETS_UI_SETTINGSPANEL_H

#include "../libqxwidgets_global.h"

#include <QWidget>

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT SettingsPanel : public QWidget {
	Q_OBJECT
	using Super = QWidget;
public:
	explicit SettingsPanel(QWidget* parent = 0);

	virtual void loadSettings() = 0;
	virtual void saveSettings() = 0;

	bool requiresRestart() const;
	bool isDirty() const;

	void setIsDirty(bool is_dirty);
	void setRequiresRestart(bool requiresRestart);

protected:
	void onBeginLoadSettings();
	void onEndLoadSettings();
	void onBeginSaveSettings();
	void onEndSaveSettings();
    virtual void onLocalization() {}

    void autoConnectEditors(QWidget* parent);

	// Settings to use to save/load.
	//Settings* settings() const;
    void changeEvent(QEvent *e) override;
protected slots:

	// Sets this settings panel as dirty (some settings are changed) and emits the signal.
	// NOTE: This will be probably called by subclasses when user changes some stuff.
	void dirtifySettings();

	void requireRestart();

signals:
	void settingsChanged();

private:
	bool m_requiresRestart;
	bool m_isDirty;
	bool m_isLoading;
	//Settings* m_settings;
};

} // namespace ui
} // namespace qx

Q_DECLARE_INTERFACE(qx::ui::SettingsPanel, "net.gejza.qx.settings")

#endif // QXWIDGETS_UI_SETTINGSPANEL_H
