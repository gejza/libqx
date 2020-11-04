#include "imageview.h"

#include <QTimer>
#include <QDebug>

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

	/*
	QTimer* t = new QTimer(this);
	connect(t, &QTimer::timeout, this, [this](){
		qInfo() << "Refresh";
		update();
		model()->dataChanged()
		//reset();
	});
	t->start(2000);*/
}

void ImageView::setImgSize(const QSize &s)
{
	setIconSize(s);
	setGridSize(s + QSize(10, 10));
}

} // namespace ui
} // namespace qx
