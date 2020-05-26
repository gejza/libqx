#ifndef QX_CMDLINE_H
#define QX_CMDLINE_H

#include "libqx_global.h"

#include <QCommandLineParser>

namespace qx {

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
//    explicit QCommandLineOption(const QString &name);
//    explicit QCommandLineOption(const QStringList &names);
//    /*implicit*/ QCommandLineOption(const QString &name, const QString &description,
//                                const QString &valueName = QString(),
//                                const QString &defaultValue = QString());
//    /*implicit*/ QCommandLineOption(const QStringList &names, const QString &description,
//                                const QString &valueName = QString(),
//                                const QString &defaultValue = QString());
//    QCommandLineOption(const QCommandLineOption &other);

	virtual ~CmdLineOptionData();

//    QCommandLineOption &operator=(const QCommandLineOption &other);
//    QCommandLineOption &operator=(QCommandLineOption &&other) noexcept { swap(other); return *this; }

//    void swap(QCommandLineOption &other) noexcept
//    { qSwap(d, other.d); }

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
	Flags _flags = 0;
};

class CmdLineOption
{
public:
	CmdLineOption() {}
	CmdLineOption(CmdLineOptionData* ref) {
		d = ref;
		if (d) d->ref.ref();
	}
	inline CmdLineOption(CmdLineOption &o) : d(o.d) { if (d) d->ref.ref(); }
	~CmdLineOption() {
		 if (d) d->detach();
	}

	inline CmdLineOption & operator=(const CmdLineOption &o);
	//inline CmdLineOption &operator=(AbstractRef *o);
	inline CmdLineOption(CmdLineOption &&o) noexcept : d(o.d) { o.d = nullptr; }
	inline CmdLineOption &operator=(CmdLineOption &&other) noexcept;

	CmdLineOption& addShortName(QChar c) {d->_shortNames.append(c);return *this;}
	CmdLineOption& setDescription(const QString &description) {d->_description=description;return *this;}
	QString description() const {return d->_description;}
	int count() const {return d ? d->_parsed : 0;}

	CmdLineOption& setDefaultValue(const QString &defaultValue) {d->_value=defaultValue;return *this;}
	QString value() const {return d ? d->_value : QString();}
private:
	CmdLineOptionData* d = nullptr;
};

inline CmdLineOption &CmdLineOption::operator=(CmdLineOption &&other) noexcept
{
	if (d) d->detach();
	d = std::move(other.d);
	return *this;
}

// cmd line
// app [options] command [options]

class LIBQX_EXPORT CmdLine // : public
{
	Q_DECLARE_TR_FUNCTIONS(CmdLine)
public:
	CmdLine();
	~CmdLine();
	void setApplicationDescription(const QString &description) {_desc=description;}
	QString applicationDescription() const {return _desc;}

	int process(const QStringList &arguments);
	int process();

	bool parse(const QStringList &arguments);
	bool parse2(const QStringList &arguments);
	QString errorText() const;

	CmdLineOptionData* findOption(const QString& name);

	//bool parseOptionValue(const QString &optionName, const QString &argument,
	//						 QStringList::const_iterator *argumentIterator,
	//						 QStringList::const_iterator argsEnd);

	CmdLineOption addOption(const QString& name);
	CmdLineOption addValueOption(const QString& name);

	void showVersion();
	void showHelp(bool include_qt = false);
	QString helpText(bool include_qt = false) const;

	QVector<CmdLineOptionData*> _opts;
	void clearOpts();
	CmdLineOption _version_opt;
	CmdLineOption _help_opt;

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

} // namespace qx

#endif // QX_CMDLINE_H
