#ifndef QX_MODEL_PROXYMODEL_H
#define QX_MODEL_PROXYMODEL_H

#include "../libqx_global.h"

#include <QSortFilterProxyModel>

namespace qx {
namespace model {
class AbstractModel;
class AbstractProxyModel;

template<typename T>
class TableModel;

class LIBQX_EXPORT IFilterRule {
public:
    virtual ~IFilterRule();
    void setChecked(bool check);
    bool checked = false;
    bool excluded = false;
    virtual bool filter(int row, const AbstractModel* model) const = 0;
    AbstractProxyModel* proxyModel = nullptr;
};

class LIBQX_EXPORT AbstractProxyModel : public QSortFilterProxyModel
{
    using Super = QSortFilterProxyModel;
public:
    using Super::Super;
    ~AbstractProxyModel() override;
    bool filterAcceptsRow(int source_row, const QModelIndex& source_parent) const override;

    void addRule(IFilterRule* rule) {
        rule->proxyModel = this;
        mFilters.append(rule);
        invalidateFilter();
    }
    void updateFilter() {
        invalidateFilter();
    }
    QList<IFilterRule*> mFilters;
};

template<typename T>
class LIBQX_EXPORT FilterRule : public IFilterRule {
    using Super = IFilterRule;
public:
    using ModelType = TableModel<T>;
    using FilterFunc = std::function<bool(const T)>;
    bool filter(int row, const AbstractModel* model) const override {
        return fnc(dynamic_cast<const ModelType*>(model)->fetchRow(row));
    }
    FilterFunc fnc;
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_PROXYMODEL_H
