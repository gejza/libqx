#include "plugin.h"

namespace qx {

Plugin::Plugin(QObject *parent)
	: Super(parent)
{

}

void Plugin::initialize()
{

}

QString Plugin::localizationFile() const
{
	return QString();
}

ui::SettingsPanel *Plugin::settingsPanel(QWidget *parent)
{
    return nullptr;
}

QToolBar *Plugin::toolBar(QWidget *parent)
{
    return nullptr;
}

} // namespace higui
