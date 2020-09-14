#include "cmdline.h"
#include "utils.h"

#include <QDebug>
#include <stdlib.h>

namespace qx {

void CmdLineOption::setValue(const QString &value)
{

}

QStringList CmdLineOption::names() const
{
	QStringList ret;
	ret << _name;
	if (!_shortName.isNull()) {
		ret << QString(_shortName);
	}
	return ret;
}

CmdLineDescription::CmdLineDescription()
{
	addOption(qsl("help"), &_help_opt).setName("help").setShortName('h').setDescription(tr("Displays help on commandline options."));

}

void CmdLineDescription::addOption(CmdLineOption *opt)
{
	m_opts << opt;
}

CmdLineOption &CmdLineDescription::addOption(const QString &name, bool *ref)
{
	auto* o = new CmdLineOptionSwitch(ref);
	o->setName(name);
	addOption(o);
	return *o;
}

CmdLineOptionCount &CmdLineDescription::addCountOption(const QString &name, int *ref)
{
	auto* o = new CmdLineOptionCount();
	o->setName(name);
	o->bind(ref);
	addOption(o);
	return *o;
}

CmdLineOptionValue &CmdLineDescription::addValueOption(const QString &name, QString *str)
{
	auto* o = new CmdLineOptionValue(str);
	o->setName(name);
	addOption(o);
	return *o;
}

CmdLineArgument &CmdLineDescription::addArgument(const QString &name, QString *str)
{
	auto* a = new CmdLineArgument();
	a->name = name;
	m_args << a;
	return *a;
}

QStringList::const_iterator CmdLineDescription::processArgs(QStringList::const_iterator fst, QStringList::const_iterator lst)
{
	auto argumentIterator = fst;
	++argumentIterator; // skip executable name
	while (argumentIterator != lst) {
		QString argument = *argumentIterator;
		if (argument.startsWith(qsl("--"))) {
			if (argument.length() > 2) {
				int assign_pos = argument.indexOf('=', 2);
				QString optionName = argument.mid(2, assign_pos >= 0 ? assign_pos-2 : -1);
				CmdLineOption *opt = findOption(optionName);
				if (opt) {
					//TODO append
					opt->parsed();
					if (assign_pos != -1 && opt->isNoValue()) {
						throw std::logic_error(tr("Unexpected value after '%1'.").arg(argument.left(assign_pos)).toStdString());
						//_errorText = tr("Unexpected value after '%1'.").arg(argument.left(assign_pos));
						//return false;
					}
					else if (opt->isReqValue() && assign_pos == -1) {
						//_errorText = tr("Missing value after '%1'.").arg(argument);
						throw std::logic_error(tr("Missing value after '%1'.").arg(argument).toStdString());
						//return false;
					}
					else {
						opt->setValue(argument.mid(assign_pos+1));
					}
				}
				else {
					throw std::logic_error(tr("Unknown option '%1'.").arg(optionName).toStdString());
					//unknownOptionNames << optionName;
					//err = true;
				}
			} else {
				break;
			}
		}
		else if (argument.startsWith('-')) {
//			if (argument.size() == 1) { // single dash ("stdin")
//				positionalArgumentList.append(argument);
//				continue;
//				//TODO
//			}
			for (int pos = 1 ; pos < argument.size(); ++pos) {
				QString optionName = argument.mid(pos, 1);
				CmdLineOption *opt = findOption(optionName);
				if (opt) {
					//TODO append
					opt->parsed();
				}
				else {
					throw std::logic_error(tr("Unknown option '%1'.").arg(optionName).toStdString());
				}
			}
		}
		else {
			return argumentIterator;
		}
		argumentIterator++;
	}

	return argumentIterator;
}

CmdLine::CmdLine()
{
	addOption(qsl("version"), &_version_opt).setShortName('V').setDescription(tr("Displays version information."));
	/*_version_opt = addOption(qsl("version"));
	_version_opt.setDescription(tr("Displays version information.")).addShortName('V');
	_help_opt = addOption(qsl("help"));
	_help_opt.setDescription(tr("Displays help on commandline options.")).addShortName('h');
	*/

//	addHelpOption();
//	addVersionOption();

//	QCommandLineOption opt(QStringList() << QStringLiteral("v") << QStringLiteral("version"), );
//	addOption(opt);

//	QCommandLineOption opt(QStringList()
//#ifdef Q_OS_WIN
//				<< QStringLiteral("?")
//#endif
//				<< QStringLiteral("h")
//				<< QStringLiteral("help"), );
//	addOption(opt);
//	QCommandLineOption optHelpAll(QStringLiteral("help-all"), tr("Displays help including Qt specific options."));
//	addOption(optHelpAll);


}

CmdLine::~CmdLine()
{
	clearOpts();
}

void CmdLine::addCommand(CmdLineCommand *cmd)
{
	m_cmds << cmd;
}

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

int CmdLine::process(const QStringList &arguments)
{
	if (!parse2(arguments)) {
		showParserMessage(QCoreApplication::applicationName() + QLatin1String(": ") + errorText() + QLatin1Char('\n'), ErrorMessage);
		//qt_call_post_routines();
		return EXIT_FAILURE;
	}
	if (_version_opt) {
		showVersion();
		//TODO
		return EXIT_FAILURE;
	}
	if (_help_opt > 0) {
		showHelp();
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
//    if (d->builtinVersionOption && isSet(QStringLiteral("version")))
//        showVersion();
//    if (d->builtinHelpOption && isSet(QStringLiteral("help")))
//        d->showHelp(EXIT_SUCCESS, false);
//    if (d->builtinHelpOption && isSet(QStringLiteral("help-all")))
//        d->showHelp(EXIT_SUCCESS, true);
}

int CmdLine::process()
{
	return process(QCoreApplication::arguments());
}

//bool CmdLine::parseOptionValue(const QString &optionName, const QString &argument, QStringList::const_iterator *argumentIterator, QStringList::const_iterator argsEnd)
//{
//	const QLatin1Char assignChar('=');
//	const auto nameHashIt = nameHash.constFind(optionName);
//	if (nameHashIt != nameHash.constEnd()) {
//		const int assignPos = argument.indexOf(assignChar);
//		const auto optionOffset = *nameHashIt;
//		const bool withValue = !commandLineOptionList.at(optionOffset).valueName().isEmpty();
//		if (withValue) {
//			if (assignPos == -1) {
//				++(*argumentIterator);
//				if (*argumentIterator == argsEnd) {
//					_errorText = QCommandLineParser::tr("Missing value after '%1'.").arg(argument);
//					return false;
//				}
//				optionValuesHash[optionOffset].append(*(*argumentIterator));
//			} else {
//				optionValuesHash[optionOffset].append(argument.mid(assignPos + 1));
//			}
//		} else {
//			if (assignPos != -1) {
//				_errorText = QCommandLineParser::tr("Unexpected value after '%1'.").arg(argument.left(assignPos));
//				return false;
//			}
//		}
//	}
//	return true;
//}

/*
CmdLineOption2 CmdLine::addOption(const QString &name)
{
	CmdLineOptionData* o = new CmdLineOptionData(name);
	o->ref.ref();
	_opts.append(o);
	return o;
}

CmdLineOption2 CmdLine::addValueOption(const QString &name)
{
	CmdLineOptionData* o = new CmdLineOptionData(name);
	o->ref.ref();
	_opts.append(o);
	return o;
}
*/

void CmdLine::showVersion()
{
	showParserMessage(QCoreApplication::applicationName() + QLatin1Char(' ')
					  + QCoreApplication::applicationVersion() + QLatin1Char('\n'),
					  UsageMessage);
}

void CmdLine::showHelp()
{
	showParserMessage(helpText(), UsageMessage);
}

static QString wrapText(const QString &names, int longestOptionNameString, const QString &description)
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

QString CmdLine::helpText() const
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
	for (const PositionalArgumentDefinition &arg : positionalArgumentDefinitions)
		usage += QLatin1Char(' ') + arg.syntax;
	text += tr("Usage: %1").arg(usage) + nl;
	if (!_desc.isEmpty())
	   text += _desc + nl;
	text += nl;
	if (!m_opts.isEmpty())
		text += tr("Options:") + nl;
	QStringList optionNameList;
	optionNameList.reserve(m_opts.size());
	int longestOptionNameString = 0;
	for (const CmdLineOption* option : qAsConst(m_opts)) {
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
	for (const CmdLineOption* option : qAsConst(m_opts)) {
		if (option->isHiddenFromHelp())
			continue;
		text += wrapText(*optionNameIterator, longestOptionNameString, option->description());
		++optionNameIterator;
	}
	if (!positionalArgumentDefinitions.isEmpty()) {
		if (!m_opts.isEmpty())
			text += nl;
		text += tr("Arguments:") + nl;
		for (const PositionalArgumentDefinition &arg : positionalArgumentDefinitions)
			text += wrapText(arg.name, longestOptionNameString, arg.description);
	}

	if (!m_cmds.isEmpty()) {
		if (!m_opts.isEmpty())
			text += nl;
		text += tr("Commands:") + nl;
		for (const auto* cmd : m_cmds) {
			text += wrapText(cmd->name, longestOptionNameString, cmd->description);
		}
	}
	return text;
}

void CmdLine::clearOpts()
{
	for (auto* o : m_opts) {
		delete o;
	}
	m_opts.clear();
}

bool CmdLine::parse2(const QStringList &args)
{
	if (args.isEmpty()) {
		qWarning("QCommandLineParser: argument list cannot be empty, it should contain at least the executable name");
		return false;
	}
	//QStringList unknownOptionNames;
	//QStringList posArgs;
	bool err = false;
	auto argumentIterator = args.begin();
	++argumentIterator; // skip executable name
	while (argumentIterator != args.end()) {
		QString argument = *argumentIterator++;
		if (argument.startsWith(qsl("--"))) {
			if (argument.length() > 2) {
				int assign_pos = argument.indexOf('=', 2);
				QString optionName = argument.mid(2, assign_pos >= 0 ? assign_pos-2 : -1);
				CmdLineOption *opt = findOption(optionName);
				if (opt) {
					//TODO append
					opt->parsed();
					if (assign_pos != -1 && opt->isNoValue()) {
						throw std::logic_error(tr("Unexpected value after '%1'.").arg(argument.left(assign_pos)).toStdString());
						_errorText = tr("Unexpected value after '%1'.").arg(argument.left(assign_pos));
						return false;
					}
					else if (opt->isReqValue() && assign_pos == -1) {
						_errorText = tr("Missing value after '%1'.").arg(argument);
						return false;
					}
					else {
						opt->setValue(argument.mid(assign_pos+1));
					}
				}
				else {
					unknownOptionNames << optionName;
					err = true;
				}
			} else {
				break;
			}
		}
		else if (argument.startsWith('-')) {
			if (argument.size() == 1) { // single dash ("stdin")
				positionalArgumentList.append(argument);
				continue;
				//TODO
			}
			for (int pos = 1 ; pos < argument.size(); ++pos) {
				QString optionName = argument.mid(pos, 1);
				CmdLineOption *opt = findOption(optionName);
				if (opt) {
					//TODO append
					opt->parsed();
				}
				else {
					unknownOptionNames << optionName;
					err = true;
				}
			}
		}
		else {
			positionalArgumentList.append(argument);
			break;
		}
	}
	if (argumentIterator != args.end()) {
		positionalArgumentList.append(QStringList(argumentIterator, args.end()));
	}
	return !err;
}

QString CmdLine::errorText() const
{
	if (!_errorText.isEmpty())
		return _errorText;
	if (unknownOptionNames.count() == 1)
		return tr("Unknown option '%1'.").arg(unknownOptionNames.first());
	if (unknownOptionNames.count() > 1)
		return tr("Unknown options: %1.").arg(unknownOptionNames.join(QStringLiteral(", ")));
	return QString();
}

CmdLineOption *CmdLineDescription::findOption(const QString &name)
{
	for (auto it=m_opts.begin();it != m_opts.end();++it) {
		if ((*it)->names().contains(name)) {
			return *it;
		}
	}
	return nullptr;
}

CmdLineOptionsInit &CmdLineOptionsInit::operator()(const char *name, char short_name, int *ref, const char *description)
{
	_owner->addCountOption(name, ref).setShortName(short_name).setDescription(description);
	return *this;
}

void CmdLineOptionCount::parsed()
{
	if (m_ref) {
		(*m_ref)++;
	}
}

void CmdLineOptionSwitch::parsed()
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = !*m_ref;
}

void CmdLineOptionValue::setValue(const QString &value)
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = value;
}

CmdLineCommand *CmdLineC::findCommand(const QString &name)
{
	for (auto* cmd : qAsConst(m_cmds)) {
		if (cmd->name == name) {
			return cmd;
		}
	}
	return nullptr;
}

CmdLineCommand *CmdLineC::process(const QStringList &arguments)
{
	auto it = processArgs(arguments.begin(), arguments.end());
	if (it != arguments.end()) {
		QString cmd_name = *it++;
		auto* cmd = findCommand(cmd_name);
		if (!cmd) {
			throw std::logic_error(tr("Unknown command '%1'.").arg(cmd_name).toStdString());
			//_errorText = tr("Unknown command '%1'.").arg(cmd_name);
			return nullptr;
		}
		cmd->processArgs(it, arguments.end());
	}
	return nullptr;
}

CmdLineCommand *CmdLineC::process()
{
	return process(QCoreApplication::arguments());
}



} // namespace qx
