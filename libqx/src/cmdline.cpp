#include "cmdline.h"
#include "utils.h"

#include <QDebug>
#include <stdlib.h>

namespace qx {

CmdLine::CmdLine()
{
	_version_opt = addOption(qsl("version"));
	_version_opt.setDescription(tr("Displays version information.")).addShortName('V');
	_help_opt = addOption(qsl("help"));
	_help_opt.setDescription(tr("Displays help on commandline options.")).addShortName('h');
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
	if (_version_opt.count() > 0) {
		showVersion();
		//TODO
		return EXIT_FAILURE;
	}
	if (_help_opt.count() > 0) {
		showHelp(false);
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

CmdLineOption CmdLine::addOption(const QString &name)
{
	CmdLineOptionData* o = new CmdLineOptionData(name);
	o->ref.ref();
	_opts.append(o);
	return o;
}

CmdLineOption CmdLine::addValueOption(const QString &name)
{
	CmdLineOptionData* o = new CmdLineOptionData(name);
	o->ref.ref();
	_opts.append(o);
	return o;
}

void CmdLine::showVersion()
{
	showParserMessage(QCoreApplication::applicationName() + QLatin1Char(' ')
					  + QCoreApplication::applicationVersion() + QLatin1Char('\n'),
					  UsageMessage);
}

void CmdLine::showHelp(bool include_qt)
{
	showParserMessage(helpText(include_qt), UsageMessage);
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

QString CmdLine::helpText(bool include_qt) const
{
	const QLatin1Char nl('\n');
	QString text;
	QString usage;
	usage += QCoreApplication::instance()->arguments().constFirst(); // executable name
	//QList<QCommandLineOption> options = commandLineOptionList;
	//if (include_qt)
	//    QCoreApplication::instance()->d_func()->addQtOptions(&options);
	if (!_opts.isEmpty())
		usage += QLatin1Char(' ') + tr("[options]");
	for (const PositionalArgumentDefinition &arg : positionalArgumentDefinitions)
		usage += QLatin1Char(' ') + arg.syntax;
	text += tr("Usage: %1").arg(usage) + nl;
	if (!_desc.isEmpty())
	   text += _desc + nl;
	text += nl;
	if (!_opts.isEmpty())
		text += tr("Options:") + nl;
	QStringList optionNameList;
	optionNameList.reserve(_opts.size());
	int longestOptionNameString = 0;
	for (const CmdLineOptionData* option : qAsConst(_opts)) {
		if (option->flags() & QCommandLineOption::HiddenFromHelp)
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
	for (const CmdLineOptionData* option : qAsConst(_opts)) {
		if (option->flags() & QCommandLineOption::HiddenFromHelp)
			continue;
		text += wrapText(*optionNameIterator, longestOptionNameString, option->_description);
		++optionNameIterator;
	}
	if (!positionalArgumentDefinitions.isEmpty()) {
		if (!_opts.isEmpty())
			text += nl;
		text += tr("Arguments:") + nl;
		for (const PositionalArgumentDefinition &arg : positionalArgumentDefinitions)
			text += wrapText(arg.name, longestOptionNameString, arg.description);
	}
	return text;
}

void CmdLine::clearOpts()
{
	for (auto* o : _opts) {
		o->detach();
	}
	_opts.clear();
}

bool CmdLine::parse(const QStringList &args)
{
	needsParsing = false;
	bool error = false;
	const QString     doubleDashString(QStringLiteral("--"));
	const QLatin1Char dashChar('-');
	const QLatin1Char assignChar('=');
	bool forcePositional = false;
	_errorText.clear();
	positionalArgumentList.clear();
	optionNames.clear();
	unknownOptionNames.clear();
	optionValuesHash.clear();
	if (args.isEmpty()) {
		qWarning("QCommandLineParser: argument list cannot be empty, it should contain at least the executable name");
		return false;
	}
//	QStringList::const_iterator argumentIterator = args.begin();
//	++argumentIterator; // skip executable name
//	for (; argumentIterator != args.end() ; ++argumentIterator) {
//		QString argument = *argumentIterator;
//		if (forcePositional) {
//			positionalArgumentList.append(argument);
//		} else if (argument.startsWith(doubleDashString)) {
//			if (argument.length() > 2) {
//				QString optionName = argument.mid(2).section(assignChar, 0, 0);
//				if (registerFoundOption(optionName)) {
//					if (!parseOptionValue(optionName, argument, &argumentIterator, args.end()))
//						error = true;
//				} else {
//					error = true;
//				}
//			} else {
//				forcePositional = true;
//			}
//		} else if (argument.startsWith(dashChar)) {
//			if (argument.size() == 1) { // single dash ("stdin")
//				positionalArgumentList.append(argument);
//				continue;
//			}
//			switch (singleDashWordOptionMode) {
//			case QCommandLineParser::ParseAsCompactedShortOptions:
//			{
//				QString optionName;
//				bool valueFound = false;
//				for (int pos = 1 ; pos < argument.size(); ++pos) {
//					optionName = argument.mid(pos, 1);
//					if (!registerFoundOption(optionName)) {
//						error = true;
//					} else {
//						const auto nameHashIt = nameHash.constFind(optionName);
//						Q_ASSERT(nameHashIt != nameHash.constEnd()); // checked by registerFoundOption
//						const auto optionOffset = *nameHashIt;
//						const bool withValue = !commandLineOptionList.at(optionOffset).valueName().isEmpty();
//						if (withValue) {
//							if (pos + 1 < argument.size()) {
//								if (argument.at(pos + 1) == assignChar)
//									++pos;
//								optionValuesHash[optionOffset].append(argument.mid(pos + 1));
//								valueFound = true;
//							}
//							break;
//						}
//						if (pos + 1 < argument.size() && argument.at(pos + 1) == assignChar)
//							break;
//					}
//				}
//				if (!valueFound && !parseOptionValue(optionName, argument, &argumentIterator, args.end()))
//					error = true;
//				break;
//			}
//			case QCommandLineParser::ParseAsLongOptions:
//			{
//				if (argument.size() > 2) {
//					const QString possibleShortOptionStyleName = argument.mid(1, 1);
//					const auto shortOptionIt = nameHash.constFind(possibleShortOptionStyleName);
//					if (shortOptionIt != nameHash.constEnd()) {
//						const auto &arg = commandLineOptionList.at(*shortOptionIt);
//						if (arg.flags() & QCommandLineOption::ShortOptionStyle) {
//							registerFoundOption(possibleShortOptionStyleName);
//							optionValuesHash[*shortOptionIt].append(argument.mid(2));
//							break;
//						}
//					}
//				}
//				const QString optionName = argument.mid(1).section(assignChar, 0, 0);
//				if (registerFoundOption(optionName)) {
//					if (!parseOptionValue(optionName, argument, &argumentIterator, args.end()))
//						error = true;
//				} else {
//					error = true;
//				}
//				break;
//			}
//			}
//		} else {
//			positionalArgumentList.append(argument);
//			if (optionsAfterPositionalArgumentsMode == QCommandLineParser::ParseAsPositionalArguments)
//				forcePositional = true;
//		}
//		if (argumentIterator == args.end())
//			break;
//	}
	return !error;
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
				CmdLineOptionData *opt = findOption(optionName);
				if (opt) {
					//TODO append
					opt->_parsed++;
					if (assign_pos != -1 && opt->isNoValue()) {
						_errorText = tr("Unexpected value after '%1'.").arg(argument.left(assign_pos));
						return false;
					}
					else if (opt->isReqValue() && assign_pos == -1) {
						_errorText = tr("Missing value after '%1'.").arg(argument);
						return false;
					}
					else {
						opt->_value = argument.mid(assign_pos+1);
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
				CmdLineOptionData *opt = findOption(optionName);
				if (opt) {
					//TODO append
					opt->_parsed++;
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

CmdLineOptionData *CmdLine::findOption(const QString &name)
{
	for (auto it=_opts.begin();it != _opts.end();++it) {
		if ((*it)->names().contains(name)) {
			return *it;
		}
	}
	return nullptr;
}

CmdLineOptionData::CmdLineOptionData(const QString &name)
{
	_name = name;
}

CmdLineOptionData::~CmdLineOptionData()
{
	//qInfo() << "Delete" << _name;
}

QStringList CmdLineOptionData::names() const
{
	QStringList ret;
	ret << _name;
	for (int i=0;i < _shortNames.count();++i) {
		ret << _shortNames.mid(i, 1);
	}
	return ret;
}

void CmdLineOptionData::detach()
{
	if (!ref.deref()) {
		delete this;
	}
}

} // namespace qx
