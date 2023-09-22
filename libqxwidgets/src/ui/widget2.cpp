#include "infobar.h"
#include "widget2.h"

#include <QToolBar>
#include <QVBoxLayout>

namespace qx {
namespace ui {

QX_CLASS_DEFINE_CATEGORY(Widget2, "qx.ui.Widget2")

Widget2::Widget2(QWidget *parent, Flags flags)
    : QWidget(parent), _flags(flags)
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
        if (_flags & ToolbarBottom) {
            layout->addWidget(_tb);
        }
        else {
            layout->insertWidget(0, _tb);
         }
		_infoPos++;
    }
    return _tb;
}

void Widget2::setWidget(QWidget* w)
{
    _widget = w;
    layout->addWidget(w);
    updateLayout();
}

void Widget2::setContentLayout(QLayout* contentLayout)
{
    layout->addLayout(contentLayout);
}

void Widget2::readSettings(QSettings& settings)
{

}

void Widget2::writeSettings(QSettings& settings)
{

}

void Widget2::updateLayout()
{

}

} // namespace ui
} // namespace qx
