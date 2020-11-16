#include "cmds.h"
#include "parser.h"
#include "command.h"
#include "option.h"

#include <QDebug>

namespace {
enum MessageType { UsageMessage, ErrorMessage };

static void showParserMessage(const QString &message, MessageType type)
{
#if defined(Q_OS_WINRT)
	if (type == UsageMessage)
		qInfo("%ls", qUtf16Printable(message));
	else
		qCritical("%ls", qUtf16Printable(message));
	return;
#elif defined(Q_OS_WIN) && !defined(QT_BOOTSTRAPPED)
	if (displayMessageBox()) {
		const UINT flags = MB_OK | MB_TOPMOST | MB_SETFOREGROUND
			| (type == UsageMessage ? MB_ICONINFORMATION : MB_ICONERROR);
		QString title;
		if (QCoreApplication::instance())
			title = QCoreApplication::instance()->property("applicationDisplayName").toString();
		if (title.isEmpty())
			title = QCoreApplication::applicationName();
		MessageBoxW(0, reinterpret_cast<const wchar_t *>(message.utf16()),
					reinterpret_cast<const wchar_t *>(title.utf16()), flags);
		return;
	}
#endif // Q_OS_WIN && !QT_BOOTSTRAPPED
	fputs(qPrintable(message), type == UsageMessage ? stdout : stderr);
}

QString wrapText(const QString &names, int longestOptionNameString, const QString &description)
{
	const QLatin1Char nl('\n');
	const QLatin1String indentation("  ");
	if (description.isEmpty())
		return indentation + names + nl;
	QString text = indentation + names.leftJustified(longestOptionNameString) + QLatin1Char(' ');
	const int indent = text.length();
	int lineStart = 0;
	int lastBreakable = -1;
	const int max = 79 - indent;
	int x = 0;
	const int len = description.length();
	for (int i = 0; i < len; ++i) {
		++x;
		const QChar c = description.at(i);
		if (c.isSpace())
			lastBreakable = i;
		int breakAt = -1;
		int nextLineStart = -1;
		if (x > max && lastBreakable != -1) {
			// time to break and we know where
			breakAt = lastBreakable;
			nextLineStart = lastBreakable + 1;
		} else if ((x > max - 1 && lastBreakable == -1) || i == len - 1) {
			// time to break but found nowhere [-> break here], or end of last line
			breakAt = i + 1;
			nextLineStart = breakAt;
		} else if (c == nl) {
			// forced break
			breakAt = i;
			nextLineStart = i + 1;
		}
		if (breakAt != -1) {
			const int numChars = breakAt - lineStart;
			//qDebug() << "breakAt=" << description.at(breakAt) << "breakAtSpace=" << breakAtSpace << lineStart << "to" << breakAt << description.mid(lineStart, numChars);
			if (lineStart > 0)
				text += QString(indent, QLatin1Char(' '));
			text += description.midRef(lineStart, numChars) + nl;
			x = 0;
			lastBreakable = -1;
			lineStart = nextLineStart;
			if (lineStart < len && description.at(lineStart).isSpace())
				++lineStart; // don't start a line with a space
			i = lineStart;
		}
	}
	return text;
}
}
namespace qx {
namespace cl {

Cmds::Cmds(DefaultAction def_act)
	: m_defAction(def_act)
{

}

CmdList *Cmds::addList(const QString &name)
{
	auto* ret = new CmdList(name, this);
	m_clist << ret;
	return ret;
}

void Cmds::addCmd(const QString &name, const QString &desc, std::function<void ()> fnc)
{
	auto* c = new CommandArg0(name, fnc);
	c->setDescription(desc);
	addCommand(c);
}

void Cmds::addCommand(Command *cmd)
{
	if (!m_defList) {
		m_defList = addList("Others");
	}
	m_defList->addCommand(cmd);
}

Command *Cmds::findCommand(const QString &name) const
{
	for (auto* cl : m_clist) {
		auto* ret = cl->findCommand(name);
		if (ret) {
			return ret;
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

Command *Cmds::process(const QStringList &args)
{
	QStringList carg = parse_cmdl(*this, ParseMode::GlobalOpts, args);
	if (_help_opt) {
		showHelp();
		exit(0);
		return nullptr;
	}

	if (carg.isEmpty()) {
		switch (m_defAction) {
		case DefaultAction::Error:
			throw std::logic_error(tr("Missing command.").toStdString());
		case DefaultAction::ReturnNull:
			finish();
			return nullptr;
		case DefaultAction::ShowHelp:
			showHelp();
			exit(1);
		}
	}
	QString cmd_name = carg.value(0);
	auto* cmd = findCommand(cmd_name);
	if (!cmd) {
		throw std::logic_error(tr("Unknown command '%1'.").arg(cmd_name).toStdString());
	}
	//cmd->parse(carg);
	if (cmd->process(carg)) {
		exit(0);
		return nullptr;
	}
	finish();
	cmd->finish();
	return cmd;
}

Command *Cmds::process()
{
	return process(QCoreApplication::arguments());
}

void Cmds::showHelp()
{
	showParserMessage(helpText(), UsageMessage);
}

QString Cmds::helpText() const
{
	const QLatin1Char nl('\n');
	QString text;
	QString usage;
	usage += QCoreApplication::instance()->arguments().constFirst(); // executable name
	//QList<QCommandLineOption> options = commandLineOptionList;
	//if (include_qt)
	//    QCoreApplication::instance()->d_func()->addQtOptions(&options);
	if (!m_opts.isEmpty())
		usage += QLatin1Char(' ') + tr("[options]");
	//for (const Argument* arg : m_args)
		usage += QLatin1Char(' ') + tr("<command>");
	text += tr("Usage: %1").arg(usage) + nl;
	if (!m_desc.isEmpty())
	   text += m_desc + nl;
	text += nl;
	if (!m_opts.isEmpty())
		text += tr("Options:") + nl;
	QStringList optionNameList;
	optionNameList.reserve(m_opts.size());
	int longestOptionNameString = 0;
	for (const cl::Option* option : qAsConst(m_opts)) {
		if (option->isHiddenFromHelp())
			continue;
		const QStringList optionNames = option->names();
		QString optionNamesString;
		for (const QString &optionName : optionNames) {
			const int numDashes = optionName.length() == 1 ? 1 : 2;
			optionNamesString += QLatin1String("--", numDashes) + optionName + QLatin1String(", ");
		}
		if (!optionNames.isEmpty())
			optionNamesString.chop(2); // remove trailing ", "
		const auto valueName = option->valueName();
		if (!valueName.isEmpty())
			optionNamesString += QLatin1String(" <") + valueName + QLatin1Char('>');
		optionNameList.append(optionNamesString);
		longestOptionNameString = qMax(longestOptionNameString, optionNamesString.length());
	}
	++longestOptionNameString;
	auto optionNameIterator = optionNameList.cbegin();
	for (const cl::Option* option : qAsConst(m_opts)) {
		if (option->isHiddenFromHelp())
			continue;
		text += wrapText(*optionNameIterator, longestOptionNameString, option->description());
		++optionNameIterator;
	}

	if (!m_clist.isEmpty()) {
		if (!m_opts.isEmpty())
			text += nl;
		text += tr("Commands:") + nl;
		for (const auto* cl : m_clist) {
			text += cl->helpText(longestOptionNameString);
		}
	}
	return text;
}

CmdList::CmdList(const QString &name, OptionsDescription* parent)
	: m_name(name), m_parent(parent)
{

}

void CmdList::addCommand(Command *cmd)
{
	qDebug() << "Add command" << typeid(*cmd).name();
	cmd->setParent(m_parent);
	m_cmds << cmd;
}

Command *CmdList::findCommand(const QString &name) const
{
	for (auto* cmd : qAsConst(m_cmds)) {
		if (cmd->name() == name) {
			return cmd;
		}
	}
	return nullptr;
}

QString CmdList::helpText(int longest_option) const
{
	QString text = m_name + '\n';
	for (const auto* cmd : m_cmds) {
		text += wrapText(cmd->name(), longest_option, cmd->description());
	}
	return text;
}

} // namespace cl
} // namespace qx
