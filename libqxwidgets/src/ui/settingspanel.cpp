#include "settingspanel.h"

#include "../ui/filepatheditorwidget.h"

#include <QEvent>
#include <QSpinBox>
#include <QComboBox>
#include <QCheckBox>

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

void SettingsPanel::autoConnectEditors(QWidget* parent) {
    auto join = [this](QWidget*w){
        if (auto* sw = qobject_cast<QSpinBox*>(w)) {
            connect(sw, &QSpinBox::valueChanged, this, &SettingsPanel::dirtifySettings);
        }
        if (auto* sw = qobject_cast<qx::ui::FilePathEditorWidget*>(w)) {
            connect(sw, &qx::ui::FilePathEditorWidget::pathChanged, this, &SettingsPanel::dirtifySettings);
        }
        if (auto* sw = qobject_cast<QComboBox*>(w)) {
            connect(sw, &QComboBox::currentIndexChanged, this, &SettingsPanel::dirtifySettings);
        }
        if (auto* sw = qobject_cast<QCheckBox*>(w)) {
            connect(sw, &QCheckBox::stateChanged, this, &SettingsPanel::dirtifySettings);
        }
    };

    for (auto* w : parent->findChildren<QWidget*>()) {
       join(w);
    }
}

} // namespace ui
} // namespace qx


