#ifndef QX_META_OBJECT_H
#define QX_META_OBJECT_H

#include <QtCore/qglobal.h>

namespace qx {
namespace meta {

class PropertyData;

class Property
{
public:
	Property(PropertyData* d);

	PropertyData* _d = nullptr;
};

} // namespace meta
} // namespace qx

#endif // QX_META_OBJECT_H
