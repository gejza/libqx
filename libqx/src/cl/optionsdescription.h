#ifndef QX_CL_OPTIONSDESCRIPTION_H
#define QX_CL_OPTIONSDESCRIPTION_H

#include "../libqx_global.h"

#include <QList>

namespace qx {
namespace cl {

class Option;
class OptionCount;
class OptionValue;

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
public:
	OptionsDescription();
	void setDescription(const QString& desc) {m_desc = desc;}

	void addOption(Option* opt) {m_opts << opt;}
	Option& addOption(const QString& name, bool* ref);
	OptionCount& addCountOption(const QString& name, int* ref);
	OptionValue& addValueOption(const QString& name, QString* str);

	OptionsDescriptionInit addOptions() {return OptionsDescriptionInit(this);};

	Option* findOption(const QString& name);
private:
	QString m_desc;
	QList<Option*> m_opts;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_OPTIONSDESCRIPTION_H
