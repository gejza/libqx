#include "traits.h"

namespace qx {
namespace di {

Traits::Traits()
{

}

void Traits::release()
{
	delete this;
}

} // namespace di
} // namespace qx
