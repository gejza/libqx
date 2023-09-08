#ifndef QX_MODEL_MODELCOLUMN_H
#define QX_MODEL_MODELCOLUMN_H

#include "../libqx_global.h"

#include <QString>
#include <QVariant>

QT_FORWARD_DECLARE_CLASS(QPainter)
QT_FORWARD_DECLARE_CLASS(QStyleOptionViewItem)

namespace qx {
namespace model {

// base class
class LIBQX_EXPORT IModelPaintDelegate
{
public:
    virtual ~IModelPaintDelegate();
    virtual void paint(QPainter* painter, const QStyleOptionViewItem &option, const QVariant& data) const = 0;
    virtual QSize sizeHint(const QStyleOptionViewItem &option) const = 0;
};

// base class
class LIBQX_EXPORT IModelColumn
{
public:
    virtual ~IModelColumn();
    QString name;

    virtual Qt::ItemFlags flags() const;

    IModelPaintDelegate* paintDelegate = nullptr;
};

// model class
template<typename T>
class ModelColumn : public IModelColumn
{
    using Super = IModelColumn;
public:
    virtual QVariant data(const T& v, int role) const = 0;
    virtual bool setData(T& v, const QVariant &value, int role) const = 0;
};

// functional
template<typename T>
class ModelColumnFnc : public ModelColumn<T>
{
    using Super = ModelColumn<T>;
public:
    using RoleFnc = std::function<QVariant(const T& v)>;
    using SetFnc = std::function<void(T& v, const QVariant& val)>;
    QMap<int, RoleFnc> roles;

    SetFnc setd;

    Qt::ItemFlags flags() const override {
        return setd ? Qt::ItemIsEditable : Qt::NoItemFlags;
    }
    QVariant data(const T& v, int role) const override {
        if (roles.contains(role)) {
            return roles.value(role)(v);
        }
        if (role == Qt::DisplayRole) {
            return data(v, Qt::EditRole);
        }
        return QVariant();
    }
    bool setData(T& v, const QVariant &value, int role) const override {
        if (role == Qt::EditRole && setd) {
            setd(v, value);
            return true;
        }
        return false;
    }

    auto* setFunc(int role, RoleFnc fnc) {
        roles.insert(role, std::move(fnc));
        return this;
    }

    auto* setFunc(SetFnc fnc) {
        setd = std::move(fnc);
        return this;
    }

    static ModelColumnFnc* make(const QString& title, RoleFnc fnc) {
        auto* ret = new ModelColumnFnc();
        ret->name = title;
        ret->roles.insert(Qt::EditRole, std::move(fnc));
        return ret;
    }

};

template<typename DBM, typename FNC>
auto* createFncColumn(DBM* m, const QString& title, FNC&& fnc) {
    auto* c = new ModelColumnFnc<typename DBM::DataType>();
    c->name = title;
    c->setFunc(Qt::EditRole, std::move(fnc));
    m->addColumn(c);
    return c;
}

} // namespace model
} // namespace qx

Q_DECLARE_METATYPE(qx::model::IModelColumn)

#endif // QX_MODEL_MODELCOLUMN_H
