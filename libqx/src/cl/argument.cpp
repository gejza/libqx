#include "argument.h"

#include <QStringList>

namespace qx {
namespace cl {

void ArgumentValue::setValue(const QString &value)
{
	Q_ASSERT(m_ref != nullptr);
	*m_ref = value;
}

ArgumentValueList::ArgumentValueList(QStringList *ref)
	: m_ref(ref)
{
	m_flags.setFlag(Multiply);
}

void ArgumentValueList::setValue(const QString &value)
{
	Q_ASSERT(m_ref != nullptr);
	m_ref->append(value);
}

QString Argument::syntax() const
{
	QString ret = QString("<%1>").arg(name);
	if (isMultiply()) {
		ret += "...";
	}
	if (isOptional()) {
		ret = QString("[%1]").arg(ret);
	}
	return ret;
}



} // namespace cl
} // namespace qx
