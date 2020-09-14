#include "optionsdescription.h"
#include "option.h"

namespace qx {
namespace cl {

OptionsDescription::OptionsDescription()
{

}

OptionCount &OptionsDescription::addCountOption(const QString &name, int *ref)
{
	auto* o = new cl::OptionCount();
	o->setName(name);
	o->bind(ref);
	addOption(o);
	return *o;
}

OptionValue &OptionsDescription::addValueOption(const QString &name, QString *str)
{
	auto* o = new cl::OptionValue(str);
	o->setName(name);
	addOption(o);
	return *o;
}

Option *OptionsDescription::findOption(const QString &name)
{
	for (auto it=m_opts.begin();it != m_opts.end();++it) {
		if ((*it)->names().contains(name)) {
			return *it;
		}
	}
	return nullptr;
}

OptionsDescriptionInit &OptionsDescriptionInit::operator()(const char *name, char short_name, int *ref, const char *description)
{
	_owner->addCountOption(name, ref).setShortName(short_name).setDescription(description);
	return *this;
}

} // namespace cl
} // namespace qx
