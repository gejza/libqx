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

} // namespace higui
