#include "infobar.h"
#include "widget2.h"

#include <QVBoxLayout>

namespace qx {
namespace ui {

Widget2::Widget2(QWidget *parent) : QWidget(parent)
{
	layout = new QVBoxLayout(this);
	layout->setMargin(0);
	layout->setSpacing(0);
	layout->addStretch(1);
}

void Widget2::addMessage(const QString &msg, const QIcon &icon)
{
	int p = findChildren<InfoBar*>().count();
	InfoBar* ib = new InfoBar(this);
	ib->setIcon(icon);
	ib->setText(msg);
	layout->insertWidget(p, ib);
}

} // namespace ui
} // namespace qx
