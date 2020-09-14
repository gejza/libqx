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
	int ci = Parser::parse(*this, args, 1);
	if (ci >= args.count()) {
		throw std::logic_error(tr("Missing command.").toStdString());
	}
	QString cmd_name = args.value(ci);
	auto* cmd = findCommand(cmd_name);
	if (!cmd) {
		throw std::logic_error(tr("Unknown command '%1'.").arg(cmd_name).toStdString());
	}
	cmd->parse(args.mid(ci));
	return cmd;
}

} // namespace cl
} // namespace qx
