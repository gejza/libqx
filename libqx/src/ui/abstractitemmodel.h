#ifndef QX_UI_ABSTRACTITEMMODEL_H
#define QX_UI_ABSTRACTITEMMODEL_H

#include "../libqx_global.h"
#include <QAbstractItemModel>

class QMenu;

namespace qx {
namespace ui {

class LIBQX_EXPORT AbstractItemModel : public QAbstractItemModel
{
	Q_OBJECT
	using Super = QAbstractItemModel;
public:
	explicit AbstractItemModel(QObject *parent = nullptr);

	virtual QObject* indexToQObject(const QModelIndex& index) const = 0;
	virtual void fillContextMenu(const QModelIndex& index, QMenu& menu);
};

} // namespace ui
} // namespace qx

#endif // QX_UI_ABSTRACTITEMMODEL_H
