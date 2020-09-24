#include "option.h"

#include <QStringList>
#include <QDebug>

namespace qx {
namespace cl {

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
	Q_ASSERT(m_ref != nullptr);
	(*m_ref)++;
}

void OptionValue::setValue(const QString &value)
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = value;
}


} // namespace cl
} // namespace qx
