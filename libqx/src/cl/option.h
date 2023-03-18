#ifndef QX_CL_OPTION_H
#define QX_CL_OPTION_H

#include "../libqx_global.h"

#include <QString>
#include <functional>

namespace qx {
namespace cl {

struct LIBQX_EXPORT ConfigValue
{
	QString value;
	const char* envname = nullptr;

	void updateFromEnv();
};

class LIBQX_EXPORT Option
{
public:
	Option();
	virtual ~Option() = default;
	Q_DISABLE_COPY(Option)

	QStringList names() const;
	Option& setName(const QString& name);
	Option& setShortName(QChar c) {_shortName = c;return *this;}

	virtual QString description() const {return _description;}
	Option& setDescription(const QString &description) {_description=description;return *this;}
private:
	QString _name;
    QChar _shortName = '\0';
	QString _description;

public:
	virtual void parsed() {}
	virtual void finish() {}
	virtual void setValue(const QString& value);


	Option& setValueName(const QString &name) {_valueName = name; return *this;}
	QString valueName() const {return _valueName;}

	bool isHiddenFromHelp() const {return false;}

	bool isReqValue() const {return !_valueName.isEmpty();}
	bool isNoValue() const {return !isReqValue();}
private:

	//! The documentation name for the value, if one is expected
	//! Example: "-o <file>" means valueName == "file"
	QString _valueName;
};

class OptionSwitch : public Option
{
public:
	OptionSwitch(bool* ref) : m_ref(ref) {}
	void parsed() Q_DECL_OVERRIDE;
private:
	bool* m_ref = nullptr;
};

class OptionCount : public Option
{
public:
	using FncCount = std::function<void(int)>;

	OptionCount& bind(int* ref) { m_ref = ref;return *this;}
	OptionCount& bind(FncCount fnc) { m_fnc = fnc;return *this;}
	//int count() const {return d ? d->_parsed : 0;}
	void parsed() Q_DECL_OVERRIDE;
	void finish() Q_DECL_OVERRIDE;
private:
	int m_count = 0;
	int* m_ref = nullptr;
	FncCount m_fnc;
};

class OptionValue : public Option
{
	using Super = Option;
public:
	OptionValue(QString* ref) : m_ref(ref) {}
	void setValue(const QString& value) Q_DECL_OVERRIDE;
	QString description() const Q_DECL_OVERRIDE;
private:
	QString* m_ref = nullptr;
};

class OptionConfigValue : public Option
{
	using Super = Option;
public:
	OptionConfigValue(ConfigValue* ref);
	void setValue(const QString& value) Q_DECL_OVERRIDE;
	QString description() const Q_DECL_OVERRIDE;
private:
	ConfigValue* m_ref = nullptr;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_OPTION_H
