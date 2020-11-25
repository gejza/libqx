#ifndef QX_CL_OPTIONSDESCRIPTION_H
#define QX_CL_OPTIONSDESCRIPTION_H

#include "../libqx_global.h"
#include "option.h"

#include <QList>
#include <QCoreApplication>

namespace qx {
namespace cl {

class OptionsDescription;

/** Class which provides convenient creation syntax to option_description.
 */
class LIBQX_EXPORT OptionsDescriptionInit {
public:
	OptionsDescriptionInit(OptionsDescription* owner) {_owner = owner;}

	OptionsDescriptionInit& operator()(const char* name, const char* description);
	OptionsDescriptionInit& operator()(const char* name, char short_name, const char* description);
	OptionsDescriptionInit& operator()(const char* name, char short_name, int* ref, const char* description);
private:
	OptionsDescription* _owner;
};

class LIBQX_EXPORT OptionsDescription
{
	Q_DECLARE_TR_FUNCTIONS(OptionsDescription)
public:
	OptionsDescription();
	Q_DISABLE_COPY(OptionsDescription)

	void setParent(OptionsDescription* parent) {m_parent = parent;}

	// obsolete
	void setApplicationDescription(const QString& desc) {setDescription(desc);}
	void setDescription(const QString& desc) {m_desc = desc;}
	QString description() const {return m_desc;}

	void addOption(Option* opt);
	Option& addOption(const QString& name, bool* ref, const QString& desc);
	OptionCount& addCountOption(const QString& name, int* ref);
	OptionCount& addCountOption(const QString& name, OptionCount::FncCount fnc);
	OptionValue& addValueOption(const QString& name, QString* str);
	OptionConfigValue& addValueOption(const QString& name, ConfigValue* val);

	OptionsDescriptionInit addOptions() {return OptionsDescriptionInit(this);};

	Option* findOption(const QString& name);

	void finish();
protected:
	OptionsDescription* m_parent = nullptr;
	bool _help_opt = false;

	QString m_desc;
	QList<Option*> m_opts;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_OPTIONSDESCRIPTION_H
