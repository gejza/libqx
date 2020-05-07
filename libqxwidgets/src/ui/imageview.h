#ifndef QXWIDGETS_UI_IMAGEVIEW_H
#define QXWIDGETS_UI_IMAGEVIEW_H

#include "../libqxwidgets_global.h"

#include <QListView>

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT ImageView : public QListView
{
	using Super = QListView;
public:
	explicit ImageView(QWidget *parent = nullptr);

	void setImgSize(const QSize& s);
};

} // namespace ui
} // namespace qx

#endif // QX_UI_IMAGEVIEW_H
