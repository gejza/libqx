#ifndef QX_MODEL_OBJECTPROPERTYMODEL_H
#define QX_MODEL_OBJECTPROPERTYMODEL_H

#include "abstractmodel.h"

namespace qx {
namespace model {

class LIBQX_EXPORT ObjectPropertyModel : public QAbstractTableModel
{
    Q_OBJECT
    //QML_ELEMENT
    //QML_ADDED_IN_MINOR_VERSION(1)

    using Super = QAbstractTableModel;
public:
    explicit ObjectPropertyModel(QObject* object = nullptr, QObject* parent = nullptr);

    Q_SLOT void setObject(QObject* object);

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    Q_SLOT void updateValues() {
        emit dataChanged(index(0, 0), index(rowCount() - 1, 1));
    }
private:
    QObject* _object = nullptr;
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_OBJECTPROPERTYMODEL_H
