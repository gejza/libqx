#include "infobar.h"
#include "widget2.h"

#include <QToolBar>
#include <QVBoxLayout>

namespace qx {
namespace ui {

Widget2::Widget2(QWidget *parent) : QWidget(parent)
{
	layout = new QVBoxLayout(this);
    //QT6 layout->setMargin(0);
	layout->setSpacing(0);
	//layout->addStretch(1);
}

void Widget2::addMessage(const QString &msg, const QIcon &icon)
{
	int p = findChildren<InfoBar*>().count();
	InfoBar* ib = new InfoBar(this);
	ib->setIcon(icon);
	ib->setText(msg);
	layout->insertWidget(_infoPos+p, ib);
}

QToolBar *Widget2::toolBar()
{
	if (!_tb) {
		_tb = new QToolBar(this);
		layout->insertWidget(0, _tb);
		_infoPos++;
    }
    return _tb;
}

void Widget2::readSettings(QSettings& settings)
{

}

void Widget2::writeSettings(QSettings& settings)
{

}

} // namespace ui
} // namespace qx
