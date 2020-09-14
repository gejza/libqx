#include "cmdargs.h"
#include "parser.h"
#include "option.h"
#include "../utils.h"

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

CmdArgs::CmdArgs()
{
}

ArgumentValue &CmdArgs::addArgument(const QString &name, QString *str)
{
	auto* ret = new ArgumentValue(str);
	ret->name = name;
	addArgument(ret);
	return *ret;
}

int CmdArgs::parse(const QStringList &args)
{
	QStringList pa = parse_cmdl(*this, ParseMode::FilterOpts, args);
	int na = 0;
	while (na < pa.count() && m_args.count()) {
		m_args.at(na)->setValue(pa.at(na));
		na++;
	}
	return 0;
}

int CmdArgs::process(const QStringList &args)
{
	parse(args);
	if (_help_opt) {
		showHelp();
		return 1;
	}
	return 0;
}

int CmdArgs::process()
{
	return process(QCoreApplication::arguments());
}

void CmdArgs::showVersion()
{
	showParserMessage(QCoreApplication::applicationName() + QLatin1Char(' ')
					  + QCoreApplication::applicationVersion() + QLatin1Char('\n'),
					  UsageMessage);
}

void CmdArgs::showHelp()
{
	showParserMessage(helpText(), UsageMessage);
}

QString CmdArgs::helpText() const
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
	for (const Argument* arg : m_args)
		usage += QLatin1Char(' ') + arg->syntax;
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
	if (!m_args.isEmpty()) {
		if (!m_opts.isEmpty())
			text += nl;
		text += tr("Arguments:") + nl;
		for (const auto* arg : m_args)
			text += wrapText(arg->name, longestOptionNameString, arg->description);
	}

	/*
	if (!m_cmds.isEmpty()) {
		if (!m_opts.isEmpty())
			text += nl;
		text += tr("Commands:") + nl;
		for (const auto* cmd : m_cmds) {
			text += wrapText(cmd->name(), longestOptionNameString, cmd->description());
		}
	}
	*/
	return text;
}

void ArgumentValue::setValue(const QString &value)
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = value;
}

} // namespace cl
} // namespace qx
