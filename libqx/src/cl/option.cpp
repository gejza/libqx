#include "option.h"

#include <QStringList>

namespace qx {
namespace cl {

Option::Option()
{

}

void Option::setValue(const QString &value)
{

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
