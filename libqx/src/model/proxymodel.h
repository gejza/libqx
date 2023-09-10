#ifndef QX_MODEL_PROXYMODEL_H
#define QX_MODEL_PROXYMODEL_H

#include "../libqx_global.h"

#include <QSortFilterProxyModel>

namespace qx {
namespace model {

template<typename T>
class TableModel;

template<typename T>
class ProxyModel : public QSortFilterProxyModel
{
    using Super = QSortFilterProxyModel;
public:
    using ModelType = TableModel<T>;
    using AcceptFnc = std::function<bool(const T& v)>;

    using Super::Super;

    bool filterAcceptsRow(int source_row, const QModelIndex& source_parent) const override {
        if (!Super::filterAcceptsRow(source_row, source_parent)) {
            return false;
        }
        auto* s = src();
        if (!s) {
            return true;
        }
        for (const auto& f : mFilters) {
            if (!f(s->fetchRow(source_row))) {
                return false;
            }
        }
        return true;
    }
    void addFnc(AcceptFnc fnc) {
        mFilters.append(fnc);
        invalidateFilter();
    }
    QList<AcceptFnc> mFilters;

    ModelType* src() const {
        auto* s = dynamic_cast<ModelType*>(sourceModel());
        assert(s);
        return s;
    }
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_PROXYMODEL_H
