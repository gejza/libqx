#include "tableview.h"

#include <QHeaderView>
#include <QMenu>

namespace qx {

TableView::TableView(QWidget *parent)
	: Super(parent)
{
	setAlternatingRowColors(true);
	horizontalHeader()->setSectionsMovable(true);
	horizontalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(horizontalHeader(), &QHeaderView::customContextMenuRequested, this, [this](const QPoint& p){
		QHeaderView* header_view = horizontalHeader();
		QMenu m;
		for (int i = 0; i < header_view->count(); i++) {
			QAction* act = m.addAction(header_view->model()->headerData(i, Qt::Horizontal, Qt::DisplayRole).toString());
			act->setData(i);
			act->setCheckable(true);
			act->setChecked(!header_view->isSectionHidden(i));
		}
		QAction* a = m.exec(header_view->mapToGlobal(p));
		if (a) {
			header_view->setSectionHidden(a->data().toInt(), !a->isChecked());
		}
	});
}

} // namespace qx
