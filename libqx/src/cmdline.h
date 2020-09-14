#ifndef QX_CMDLINE_H
#define QX_CMDLINE_H

#include "cl/option.h"
#include "libqx_global.h"

#include <QString>

#include <QCoreApplication>
#include <QHash>

namespace qx {


class LIBQX_EXPORT CmdLineArgument
{
public:
	Q_DISABLE_COPY(CmdLineArgument)
	CmdLineArgument() = default;
	virtual ~CmdLineArgument() = default;

	QString name;
	QString description;
	QString syntax;
};

// options group
class LIBQX_EXPORT CmdLineDescription
{
	Q_DECLARE_TR_FUNCTIONS(CmdLineDescription)
public:
	CmdLineDescription();
	void addOption(cl::Option* opt);
	cl::Option& addOption(const QString& name, bool* ref);
	cl::OptionCount& addCountOption(const QString& name, int* ref);
	cl::OptionValue& addValueOption(const QString& name, QString* str);

	CmdLineArgument& addArgument(const QString& name, QString* str);

	cl::Option* findOption(const QString& name);

	QStringList::const_iterator processArgs(QStringList::const_iterator fst, QStringList::const_iterator lst);
protected:
	QList<cl::Option*> m_opts;
	QList<CmdLineArgument*> m_args;
	bool _help_opt = false;
};

class LIBQX_EXPORT CmdLineCommand : public CmdLineDescription
{
public:
	Q_DISABLE_COPY(CmdLineCommand)
	CmdLineCommand() {}
	virtual ~CmdLineCommand() = default;

	QString name;
	QString description;
};

// cmd line
// app [options] command [options]

class CmdLine;

/** Class which provides convenient creation syntax to option_description.
 */
class LIBQX_EXPORT CmdLineOptionsInit {
public:
	CmdLineOptionsInit(CmdLine* owner) {_owner = owner;}

	CmdLineOptionsInit& operator()(const char* name, const char* description);
	CmdLineOptionsInit& operator()(const char* name, char short_name, const char* description);
	CmdLineOptionsInit& operator()(const char* name, char short_name, int* ref, const char* description);
private:
	CmdLine* _owner;
};

class LIBQX_EXPORT CmdLine : public CmdLineDescription
{
	Q_DECLARE_TR_FUNCTIONS(CmdLine)
public:
	CmdLine();
	~CmdLine();
	void setApplicationDescription(const QString &description) {_desc=description;}
	QString applicationDescription() const {return _desc;}


	CmdLineArgument& addArgument();
	CmdLineCommand& addCommand();
	void addCommand(CmdLineCommand* cmd);

	CmdLineOptionsInit addOptions() {return CmdLineOptionsInit(this);};

	int process(const QStringList &arguments);
	int process();

	bool parse2(const QStringList &arguments);
	QString errorText() const;



	//CmdLineOption2 addOption(const QString& name);
	//CmdLineOption2 addValueOption(const QString& name);

	void showVersion();
	void showHelp();
	QString helpText() const;

	QList<CmdLineCommand*> m_cmds;
	//QVector<CmdLineOptionData*> _opts;

	void clearOpts();
	bool _version_opt = false;

	//QCommandLineParser parser;
	QString _desc;


	//! Error text set when parse() returns false
	 QString _errorText;
	 //! The command line options used for parsing
	// QList<QCommandLineOption> commandLineOptionList;
	 //! Hash mapping option names to their offsets in commandLineOptionList and optionArgumentList.
	QHash<QString, int> nameHash;
	 //! Option values found (only for options with a value)
	 QHash<int, QStringList> optionValuesHash;
	 //! Names of options found on the command line.
	 QStringList optionNames;
	 //! Arguments which did not belong to any option.
	 QStringList positionalArgumentList;
	 //! Names of options which were unknown.
	 QStringList unknownOptionNames;
	 //! Application description
	 //QString description;
	 //! Documentation for positional arguments
	 struct PositionalArgumentDefinition
	 {
		 QString name;
		 QString description;
		 QString syntax;
	 };
	 QVector<PositionalArgumentDefinition> positionalArgumentDefinitions;
	 //! The parsing mode for "-abc"
	 //QCommandLineParser::SingleDashWordOptionMode singleDashWordOptionMode;
	 //! How to parse "arg -option"
	 //QCommandLineParser::OptionsAfterPositionalArgumentsMode optionsAfterPositionalArgumentsMode;
	 //! Whether addVersionOption was called
	 //bool builtinVersionOption;
	 //! Whether addHelpOption was called
	 //bool builtinHelpOption;
	 //! True if parse() needs to be called
	 //bool needsParsing;
};

class LIBQX_EXPORT CmdLineC : public CmdLine
{
	using Super = CmdLine;
public:
	CmdLineCommand* findCommand(const QString& name);
	CmdLineCommand* process(const QStringList &arguments);
	CmdLineCommand* process();
};

} // namespace qx

#endif // QX_CMDLINE_H
