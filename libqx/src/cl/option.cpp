#include "option.h"

#include <QStringList>
#include <QDebug>

namespace qx {
namespace cl {

void ConfigValue::updateFromEnv()
{
	if (envname && !qEnvironmentVariableIsEmpty(envname)) {
		value = qEnvironmentVariable(envname);
	}
}

Option::Option()
{

}

void Option::setValue(const QString &value)
{

}

Option& Option::setName(const QString &name)
{
	QStringList nn = name.split(',');
	for(QString n : nn) {
		if (n.size() == 1) {
			setShortName(n.at(0));
		}
		else {
			if (!_name.isEmpty()) {
				qWarning() << "Option" << n << "already set to" << _name;
			}
			_name = n;
		}
	}
	return *this;
}

QStringList Option::names() const
{
	QStringList ret;
	ret << _name;
	if (!_shortName.isNull()) {
		ret << QString(_shortName);
	}
	return ret;
}

void OptionSwitch::parsed()
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = !*m_ref;
}

void OptionCount::parsed()
{
	m_count++;
}

void OptionCount::finish()
{
	if (m_ref) {
		*m_ref = m_count;
	}
	if (m_fnc && m_count) {
		m_fnc(m_count);
	}
}

void OptionValue::setValue(const QString &value)
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = value;
}

QString OptionValue::description() const
{
	Q_CHECK_PTR(m_ref);
	if (m_ref->isEmpty()) {
		return Super::description();
	}
	return Super::description() + " default: " + *m_ref;
}

OptionConfigValue::OptionConfigValue(ConfigValue *ref)
 : m_ref(ref)
{
	if (ref->envname) {
		setValueName(ref->envname);
	}
	else {
		setValueName("value");
	}
}

void OptionConfigValue::setValue(const QString &value)
{
	Q_CHECK_PTR(m_ref);
	m_ref->value = value;
}

QString OptionConfigValue::description() const
{
	Q_CHECK_PTR(m_ref);
	QString d = Super::description();
	if (m_ref->envname) {
		d += "env: ";
		d += m_ref->envname;
	}
	if (!m_ref->value.isEmpty()) {
		d += " default: " + m_ref->value;
	}
	return d.trimmed();
}

} // namespace cl
} // namespace qx
