#include "mixin.h"
#include "traits.h"

#include <QVariant>

namespace qx {
namespace di {

Mixin::Mixin()
{

}

Mixin::~Mixin()
{
	for (auto it=m_traits.begin();it != m_traits.end();++it) {
		(*it)->release();
	}
}

bool Mixin::Iterator::next()
{
	if (m_traitIndex >= m_mixin.m_traits.size()) {
		return false;
	}
	m_propIndex++;
	while (m_propIndex >= m_mixin.m_traits.at(m_traitIndex)->propertyCount()) {
		m_traitIndex++;
		m_propIndex = 0;
		if (m_traitIndex >= m_mixin.m_traits.size()) {
			return false;
		}
	}
	return true;
}

QString Mixin::Iterator::key() const
{
	return m_mixin.m_traits.at(m_traitIndex)->propertyName(m_propIndex);
}

QVariant Mixin::Iterator::value() const
{
	return m_mixin.m_traits.at(m_traitIndex)->propertyValue(m_propIndex);
}

} // namespace di
} // namespace qx
