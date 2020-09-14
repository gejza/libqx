#include "cmds.h"
#include "parser.h"
#include "command.h"

namespace qx {
namespace cl {

Cmds::Cmds()
{

}

Command *Cmds::findCommand(const QString &name)
{
	for (auto* cmd : qAsConst(m_cmds)) {
		if (cmd->name() == name) {
			return cmd;
		}
	}
	return nullptr;
}

Command *Cmds::parse(const QStringList &args)
{
	QStringList carg = parse_cmdl(*this, ParseMode::GlobalOpts, args);
	if (carg.isEmpty()) {
		throw std::logic_error(tr("Missing command.").toStdString());
	}
	QString cmd_name = carg.value(0);
	auto* cmd = findCommand(cmd_name);
	if (!cmd) {
		throw std::logic_error(tr("Unknown command '%1'.").arg(cmd_name).toStdString());
	}
	cmd->parse(carg);
	return cmd;
}

Command *Cmds::process()
{
	return parse(QCoreApplication::arguments());
}

} // namespace cl
} // namespace qx
