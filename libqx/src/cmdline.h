#ifndef QX_CMDLINE_H
#define QX_CMDLINE_H

#include "libqx_global.h"

#include <QCommandLineParser>

namespace qx {
namespace cl {

}

class LIBQX_EXPORT CmdLineOption
{
public:
	Q_DISABLE_COPY(CmdLineOption)

	CmdLineOption() {}
	virtual ~CmdLineOption() = default;

	virtual void parsed() {}
	virtual void setValue(const QString& value);

	CmdLineOption& setName(const QString& name) {_name = name; return *this;}
	CmdLineOption& setShortName(QChar c) {_shortName = c;return *this;}
	CmdLineOption& setDescription(const QString &description) {_description=description;return *this;}

	CmdLineOption& setValueName(const QString &name) {_valueName = name; return *this;}
	QString valueName() const {return _valueName;}

	QString description() const {return _description;}
	bool isHiddenFromHelp() const {return false;}
	QStringList names() const;

	bool isReqValue() const {return !_valueName.isEmpty();}
	bool isNoValue() const {return !isReqValue();}
private:
	QString _name;
	QChar _shortName = 0;
	//! The documentation name for the value, if one is expected
	//! Example: "-o <file>" means valueName == "file"
	QString _valueName;
	//! The description used for this option.
	QString _description;
};

class CmdLineOptionSwitch : public CmdLineOption
{
public:
	CmdLineOptionSwitch(bool* ref) : m_ref(ref) {}
	void parsed() Q_DECL_OVERRIDE;
private:
	bool* m_ref = nullptr;
};

class CmdLineOptionCount : public CmdLineOption
{
public:
	CmdLineOptionCount& bind(int* ref) { m_ref = ref;return *this;}
	//int count() const {return d ? d->_parsed : 0;}
	void parsed() Q_DECL_OVERRIDE;
private:
	int* m_ref = nullptr;
};

class CmdLineOptionValue : public CmdLineOption
{
public:
	CmdLineOptionValue(QString* ref) : m_ref(ref) {}
	void setValue(const QString& value) Q_DECL_OVERRIDE;
private:
	QString* m_ref = nullptr;
};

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
	void addOption(CmdLineOption* opt);
	CmdLineOption& addOption(const QString& name, bool* ref);
	CmdLineOptionCount& addCountOption(const QString& name, int* ref);
	CmdLineOptionValue& addValueOption(const QString& name, QString* str);

	CmdLineArgument& addArgument(const QString& name, QString* str);

	CmdLineOption* findOption(const QString& name);

	QStringList::const_iterator processArgs(QStringList::const_iterator fst, QStringList::const_iterator lst);
protected:
	QList<CmdLineOption*> m_opts;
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


/*
class LIBQX_EXPORT CmdLineOptionData
{
public:
	Q_DISABLE_COPY(CmdLineOptionData)
	enum Flag {
		//HiddenFromHelp = 0x1,
		ShortOptionStyle = 0x2,
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	explicit CmdLineOptionData(const QString &name);

	virtual ~CmdLineOptionData();

	QStringList names() const;



	void setValueName(const QString &name);
	QString valueName() const {return _valueName;}



	void setDefaultValue(const QString &defaultValue);
	void setDefaultValues(const QStringList &defaultValues);
	QStringList defaultValues() const;

	Flags flags() const {return _flags;}
	void setFlags(Flags aflags);

	bool isReqValue() const {return !_value.isEmpty();}
	bool isNoValue() const {return !isReqValue();}

	int _parsed = 0;
	QString _shortNames;
	mutable QAtomicInt ref;

	void detach();
	//! The list of names used for this option.
	QString _name;
	//! The documentation name for the value, if one is expected
	//! Example: "-o <file>" means valueName == "file"
	QString _valueName;
	//! The description used for this option.
	QString _description;
	//! The list of default values used for this option.
	QStringList _defaultValues;
	QString _value;
	Flags _flags;
};
*/

/*
class CmdLineOption2
{
public:
	CmdLineOption2() {}
	CmdLineOption2(CmdLineOptionData* ref) {
		d = ref;
		if (d) d->ref.ref();
	}
	inline CmdLineOption2(CmdLineOption2 &o) : d(o.d) { if (d) d->ref.ref(); }
	~CmdLineOption2() {
		 if (d) d->detach();
	}

	inline CmdLineOption2 & operator=(const CmdLineOption2 &o);
	//inline CmdLineOption &operator=(AbstractRef *o);
	inline CmdLineOption2(CmdLineOption2 &&o) noexcept : d(o.d) { o.d = nullptr; }
	inline CmdLineOption2 &operator=(CmdLineOption2 &&other) noexcept;

	CmdLineOption2& addShortName(QChar c) {d->_shortNames.append(c);return *this;}
	CmdLineOption2& setDescription(const QString &description) {d->_description=description;return *this;}
	QString description() const {return d->_description;}
	int count() const {return d ? d->_parsed : 0;}

	CmdLineOption2& setDefaultValue(const QString &defaultValue) {d->_value=defaultValue;return *this;}
	QString value() const {return d ? d->_value : QString();}
private:
	CmdLineOptionData* d = nullptr;
};

inline CmdLineOption2 &CmdLineOption2::operator=(CmdLineOption2 &&other) noexcept
{
	if (d) d->detach();
	d = std::move(other.d);
	return *this;
}

*/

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
	 QCommandLineParser::SingleDashWordOptionMode singleDashWordOptionMode;
	 //! How to parse "arg -option"
	 QCommandLineParser::OptionsAfterPositionalArgumentsMode optionsAfterPositionalArgumentsMode;
	 //! Whether addVersionOption was called
	 bool builtinVersionOption;
	 //! Whether addHelpOption was called
	 bool builtinHelpOption;
	 //! True if parse() needs to be called
	 bool needsParsing;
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
