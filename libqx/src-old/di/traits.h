#ifndef QX_DI_TRAITS_H
#define QX_DI_TRAITS_H

#include "../libqx_global.h"

class QVariant;

namespace qx {
namespace di {

class LIBQX_EXPORT Traits
{
public:
	Traits();
	virtual ~Traits() = default;

	virtual void release();

	virtual int propertyCount() const = 0;
	virtual QString propertyName(int i) const = 0;
	virtual QVariant propertyValue(int i) const = 0;
};

} // namespace di
} // namespace qx

#endif // QX_DI_TRAITS_H
