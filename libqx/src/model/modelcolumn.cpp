#include "modelcolumn.h"

namespace qx {
namespace model {

IModelColumn::~IModelColumn() = default;

Qt::ItemFlags IModelColumn::flags() const
{
    return Qt::NoItemFlags;
}

IModelPaintDelegate::~IModelPaintDelegate() = default;


} // namespace model
} // namespace qx
