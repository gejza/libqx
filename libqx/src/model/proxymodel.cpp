#include "proxymodel.h"
#include "abstractmodel.h"

namespace qx {
namespace model {

IFilterRule::~IFilterRule() = default;

AbstractProxyModel::~AbstractProxyModel()
{
    qDeleteAll(mFilters);
}

bool AbstractProxyModel::filterAcceptsRow(int source_row, const QModelIndex& source_parent) const {
    if (!Super::filterAcceptsRow(source_row, source_parent)) {
        return false;
    }
    for (const auto& f : mFilters) {
        if (f->checked) {
            if (!f->filter(source_row, qobject_cast<AbstractModel*>(sourceModel()))) {
                return false;
            }
        }
    }
    return true;
}

void IFilterRule::setChecked(bool check) {
    checked = check;
    proxyModel->updateFilter();
}




} // namespace model
} // namespace qx
