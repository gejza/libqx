#include "abstractitemmodel.h"

namespace qx {
namespace ui {

AbstractItemModel::AbstractItemModel(QObject *parent)
	: Super(parent)
{

}

void AbstractItemModel::fillContextMenu(const QModelIndex &index, QMenu &menu)
{
	Q_UNUSED(index)
	Q_UNUSED(menu)
}

} // namespace ui
} // namespace qx
