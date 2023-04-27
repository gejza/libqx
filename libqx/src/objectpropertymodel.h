#ifndef QX_OBJECTPROPERTYMODEL_H
#define QX_OBJECTPROPERTYMODEL_H

#include "abstractmodel.h"

namespace qx {

class LIBQX_EXPORT ObjectPropertyModel : public AbstractTableModel
{
    Q_OBJECT
    //QML_ELEMENT
    //QML_ADDED_IN_MINOR_VERSION(1)

    using Super = AbstractTableModel;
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

} // namespace qx

#endif // QX_OBJECTPROPERTYMODEL_H
