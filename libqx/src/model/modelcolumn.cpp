#include "modelcolumn.h"

#include <QAbstractItemModel>

namespace qx {
namespace model {

IModelColumn::~IModelColumn() = default;

Qt::ItemFlags IModelColumn::flags() const
{
    return Qt::NoItemFlags;
}




} // namespace model
} // namespace qx
