#include "bindobject.h"

#include <QMetaMethod>

namespace qx {
namespace vm {

BindObject::BindObject(QObject *parent)
	: Super(parent)
{

}

QMetaMethod BindObject::notifyMethod()
{
	return QMetaMethod::fromSignal(&BindObject::updated);
}

/*
BindingRef::BindingRef(AbstractRef *ref)
	: _ref(ref)
{
	bo = new BindObject();
	ref->binding(bo);
}
*/

} // namespace vm
} // namespace qx
