#include "settingspanel.h"

#include <QEvent>

namespace qx {
namespace ui {

SettingsPanel::SettingsPanel(QWidget* parent)
	: QWidget(parent), m_requiresRestart(false), m_isDirty(false), m_isLoading(false)
{

}

void SettingsPanel::changeEvent(QEvent *e)
{
    QWidget::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        onLocalization();
        break;
    default:
        break;
    }
}

void SettingsPanel::onBeginLoadSettings()
{
	m_isLoading = true;
}

void SettingsPanel::onEndLoadSettings()
{
	m_isLoading = false;
	setRequiresRestart(false);
	setIsDirty(false);
}

void SettingsPanel::onBeginSaveSettings()
{

}

void SettingsPanel::onEndSaveSettings()
{
	setIsDirty(false);
}

void SettingsPanel::dirtifySettings()
{
	if (!m_isLoading) {
		setIsDirty(true);
		emit settingsChanged();
	}
}

bool SettingsPanel::requiresRestart() const
{
	return m_requiresRestart;
}

void SettingsPanel::setRequiresRestart(bool requiresRestart)
{
	m_requiresRestart = requiresRestart;
}

void SettingsPanel::requireRestart()
{
	setRequiresRestart(true);
}

bool SettingsPanel::isDirty() const
{
	return m_isDirty;
}

void SettingsPanel::setIsDirty(bool is_dirty)
{
	m_isDirty = is_dirty;
}

} // namespace ui
} // namespace qx


