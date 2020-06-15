#ifndef QX_TABLEVIEW_H
#define QX_TABLEVIEW_H

#include "libqxwidgets_global.h"
#include <QTableView>

namespace qx {

class LIBQXWIDGETS_EXPORT TableView : public QTableView
{
	using Super = QTableView;
public:
	explicit TableView(QWidget *parent = nullptr);

	//TODO: save to settings
};

} // namespace qx

#endif // QX_TABLEVIEW_H
