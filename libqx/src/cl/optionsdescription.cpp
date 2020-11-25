#include "optionsdescription.h"
#include "option.h"
#include "../utils.h"

#include <QDebug>

namespace qx {
namespace cl {

OptionsDescription::OptionsDescription()
{
	addOption(qsl("h,help"), &_help_opt, tr("Displays help on commandline options."));
}

void OptionsDescription::addOption(Option *opt)
{
	for (QString n : opt->names()) {
		auto* o = findOption(n);
		if (o) {
			qWarning() << "Option with name" << n << "alrerady exists";
		}
	}
	m_opts.append(opt);
}

Option &OptionsDescription::addOption(const QString &name, bool *ref, const QString &desc)
{
	auto* o = new cl::OptionSwitch(ref);
	o->setName(name);
	if (!desc.isEmpty()) {
		o->setDescription(desc);
	}
	addOption(o);
	return *o;
}

OptionCount &OptionsDescription::addCountOption(const QString &name, int *ref)
{
	auto* o = new cl::OptionCount();
	o->setName(name);
	o->bind(ref);
	addOption(o);
	return *o;
}

OptionCount &OptionsDescription::addCountOption(const QString &name, OptionCount::FncCount fnc)
{
	auto* o = new cl::OptionCount();
	o->setName(name);
	o->bind(fnc);
	addOption(o);
	return *o;
}

OptionValue &OptionsDescription::addValueOption(const QString &name, QString *str)
{
	auto* o = new cl::OptionValue(str);
	o->setName(name);
	o->setValueName("value");
	addOption(o);
	return *o;
}

OptionConfigValue &OptionsDescription::addValueOption(const QString &name, ConfigValue *val)
{
	auto* o = new cl::OptionConfigValue(val);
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
	if (m_parent) {
		return m_parent->findOption(name);
	}
	return nullptr;
}

void OptionsDescription::finish()
{
	for (auto it=m_opts.begin();it != m_opts.end();++it) {
		(*it)->finish();
	}
}

OptionsDescriptionInit &OptionsDescriptionInit::operator()(const char *name, char short_name, int *ref, const char *description)
{
	_owner->addCountOption(name, ref).setShortName(short_name).setDescription(description);
	return *this;
}

} // namespace cl
} // namespace qx
