#ifndef QX_MODEL_ABSTRACTMODEL_H
#define QX_MODEL_ABSTRACTMODEL_H

#include "modelcolumn.h"
#include <QAbstractItemModel>
#include <QVariant>
#include <functional>

namespace qx {
namespace model {

class LIBQX_EXPORT AbstractModel : public QAbstractItemModel
{
	Q_OBJECT

	using Super = QAbstractItemModel;
public:
	explicit AbstractModel(QObject *parent = nullptr);
};

class LIBQX_EXPORT AbstractTableModel : public AbstractModel
{
	Q_OBJECT

	using Super = AbstractModel;
public:
	explicit AbstractTableModel(QObject *parent = nullptr);

	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex sibling(int row, int column, const QModelIndex &) const override;
	Qt::ItemFlags flags(const QModelIndex &index) const override;
    QHash<int, QByteArray> roleNames() const override;
	using QObject::parent;

    virtual IModelColumn* getColumn(int col) const = 0;

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override final;

private:
    Q_DISABLE_COPY(AbstractTableModel)
	QModelIndex parent(const QModelIndex &) const override;
	bool hasChildren(const QModelIndex &parent) const override;
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_ABSTRACTMODEL_H
