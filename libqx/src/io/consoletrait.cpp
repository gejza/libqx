#include "consoletrait.h"
#include "../scriptengine.h"

#include <QStringList>

namespace qx {
namespace io {

ConsoleTrait::ConsoleTrait()
{

}

QString ConsoleTraitNull::exec(const QString &)
{
	return QString();
}

QStringList ConsoleTraitNull::complete(const QString &, QString &)
{
	return QStringList();
}

void ConsoleTraitNull::registerObject(const QString &, QObject *)
{

}

QString ConsoleTraitAliases::exec(const QString &cmd)
{
	QStringList cl = cmd.split(' ');
	if (m_cmds.contains(cl.value(0))) {
		m_cmds.value(cl.value(0))(cl.mid(1));
	}
	else if (m_base) {
		return m_base->exec(cmd);
	}
	return "";
}

QStringList ConsoleTraitAliases::complete(const QString &s, QString &pref)
{
	QStringList ret = m_base->complete(s, pref);
	for (auto it=m_cmds.begin();it != m_cmds.end();++it) {
		if (it.key().startsWith(s)) {
			ret << it.key();
		}
	}
	return ret;
}

void ConsoleTraitAliases::addCmd(const QString &name, ConsoleTraitAliases::Cmd cmd)
{
	m_cmds.insert(name, cmd);
}

QString ScriptTrait::exec(const QString &cmd)
{
    return ScriptEngine::instance()->runCmd(cmd);
}

QStringList ScriptTrait::complete(const QString& cmd, QString& pref)
{
    return ScriptEngine::instance()->complete(cmd, pref);
}

} // namespace io
} // namespace qx
