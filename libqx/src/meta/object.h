#ifndef QX_META_OBJECT_H
#define QX_META_OBJECT_H

#include "../libqx_global.h"

namespace qx {
namespace meta {

class PropertyData;

class LIBQX_EXPORT Property
{
public:
	Property(const PropertyData* d);

	const PropertyData* _d = nullptr;
};

} // namespace meta
} // namespace qx

#endif // QX_META_OBJECT_H
