#include "imageview.h"

namespace qx {
namespace ui {

ImageView::ImageView(QWidget *parent)
	: Super(parent)
{
	//setDragEnabled(true);
	setViewMode(QListView::IconMode);

	setSpacing(10);
	setFlow(QListView::LeftToRight);
	setWordWrap(true);
	setWrapping(true);
	setUniformItemSizes(true);
	setResizeMode(QListView::Adjust);
	//setMovement(QListView::Snap);
	//setAcceptDrops(true);
	//setDropIndicatorShown(true);
}

void ImageView::setImgSize(const QSize &s)
{
	setIconSize(s);
	setGridSize(s + QSize(10, 10));
}

} // namespace ui
} // namespace qx
