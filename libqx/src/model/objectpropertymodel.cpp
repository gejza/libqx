#include "objectpropertymodel.h"

#include <QMetaProperty>

namespace qx {
namespace model {

ObjectPropertyModel::ObjectPropertyModel(QObject *object, QObject *parent)
    : Super(parent)
{
    if (object) {
        setObject(object);
    }
}

void ObjectPropertyModel::setObject(QObject *object)
{
    beginResetModel();
    if (_object) {
        disconnect(_object, nullptr, this, nullptr);
    }
    _object = object;
    if (_object) {
        int mi = metaObject()->indexOfSlot(
            QMetaObject::normalizedSignature("updateValues()"));
        for (int idx = 0; idx < _object->metaObject()->propertyCount(); idx++) {
            QMetaProperty metaProperty = _object->metaObject()->property(idx);
            if (metaProperty.hasNotifySignal()) {
                connect(_object, metaProperty.notifySignal(), this,
                        metaObject()->method(mi));
            }
        }
    }
    endResetModel();
}

QVariant ObjectPropertyModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal) {
        switch (section) {
        case 0:
            return tr("Name");

        case 1:
            return tr("Value");

        default:
            return QVariant();
        }
    }
    return QVariant();
}

int ObjectPropertyModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return _object ? _object->metaObject()->propertyCount() : 0;
}

int ObjectPropertyModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return 2;
}

QVariant ObjectPropertyModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || !_object)
        return QVariant();

    switch (role) {
    case Qt::DisplayRole:
        if (index.column() == 0) {
            return QString::fromUtf8(
                _object->metaObject()->property(index.row()).name());
        } else {
            return _object->metaObject()->property(index.row()).read(_object);
        }
        // return QString("%1, %2").arg(index.column()).arg(index.row());
    default:
        break;
    }

    return QVariant();
}

} // namespace model
} // namespace qx
