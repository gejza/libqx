#include "cmdargs.h"
#include "parser.h"
#include "option.h"
#include "argument.h"
#include "../utils.h"

#include "../exception.h"

#include <QDebug>

#define qsltr qsl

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
    /*if (displayMessageBox()) {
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
    }*/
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
            text += description.mid(lineStart, numChars) + nl;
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

ArgumentValue &CmdArgs::addArgument(const QString &name, QString *str, bool req)
{
	auto* ret = new ArgumentValue(str);
	ret->name = name;
	ret->setRequired(req);
	addArgument(ret);
	return *ret;
}

ArgumentValueList &CmdArgs::addArgument(const QString &name, QStringList *str, const QString &desc)
{
	auto* ret = new ArgumentValueList(str);
	ret->name = name;
	ret->setDescription(desc);
	addArgument(ret);
	return *ret;
}

int CmdArgs::parse(const QStringList &args)
{
	QStringList pa = parse_cmdl(*this, ParseMode::FilterOpts, args);
	if (_help_opt) {
		return 0;
	}
	auto ica = m_args.begin();
	auto ipa = pa.begin();
	while (ica != m_args.end()) {
		if (ipa == pa.end()) {
			// dosly argumenty
			if ((*ica)->isReqValue()) {
				// error req
				THROW_ERR(qsltr("Argument '%1' is requiered.").arg((*ica)->name));
				//throw std::logic_error(qsltr("Argument '%1' is requiered.").arg((*ica)->name).toStdString());
			}
			break;
		}
		if (*ipa == "--" && (*ica)->isMultiply()) {
			++ica; ++ipa;
			continue;
		}
		(*ica)->setValue(*ipa);
		++ipa;
		if (!(*ica)->isMultiply()) {
			++ica;
		}
	}
	// unknown args
	while (ipa != pa.end()) {
		qWarning() << "Unknown positional argument" << *ipa;
		++ipa;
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
	finish();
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
	if (!m_opts.isEmpty()) {
		usage += QLatin1Char(' ') + tr("[options]");
	}
	bool mult_arg = false;
	for (const Argument* arg : m_args) {
		if (mult_arg) {
			usage += qsl(" [--]");
		}
		usage += QLatin1Char(' ') + arg->syntax();
		if (arg->isMultiply()) {
			mult_arg = true;
		}
	}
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
			text += wrapText(arg->name, longestOptionNameString, arg->description());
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

} // namespace cl
} // namespace qx
