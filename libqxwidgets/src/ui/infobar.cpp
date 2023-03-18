#include "infobar.h"

#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QToolButton>
#include <QDebug>

namespace qx {
namespace ui {

InfoBar::InfoBar(QWidget *parent)
	: Super(parent)
{
	QPalette pal = palette();
	pal.setColor(QPalette::Window, QColor(255, 255, 225));
	pal.setColor(QPalette::WindowText, Qt::black);

	setPalette(pal);
	setFrameStyle(QFrame::Panel | QFrame::Raised);
	setLineWidth(1);
	setAutoFillBackground(true);

	QHBoxLayout *hbox = new QHBoxLayout(this);
    hbox->setContentsMargins(2,2,2,2);

	//if (!info.icon.isNull()) {
		infoWidgetIcon = new QLabel(this);
		infoWidgetIcon->setVisible(false);
		hbox->addWidget(infoWidgetIcon);
	//}

	infoWidgetLabel = new QLabel(this);
	infoWidgetLabel->setWordWrap(true);
	hbox->addWidget(infoWidgetLabel);

//	if (!info.buttonText.isEmpty()) {
		QToolButton *infoWidgetButton = new QToolButton;
		infoWidgetButton->setText("open...");
		//infoWidgetButton->setProperty("infoId", info.id);
		//connect(infoWidgetButton, SIGNAL(clicked()), info.object, info.buttonPressMember);

		hbox->addWidget(infoWidgetButton);
//	}

	QToolButton *infoWidgetCloseButton = new QToolButton(this);
	//infoWidgetCloseButton->setProperty("infoId", info.id);

	// need to connect to cancelObjectbefore connecting to cancelButtonClicked,
	// because the latter removes the button and with it any connect
//	if (info.cancelObject)
//		connect(infoWidgetCloseButton, SIGNAL(clicked()),
//				info.cancelObject, info.cancelButtonPressMember);
//	connect(infoWidgetCloseButton, SIGNAL(clicked()), SLOT(cancelButtonClicked()));
	connect(infoWidgetCloseButton, &QToolButton::clicked, this, &InfoBar::closeRequest);
	connect(this, &InfoBar::closeRequest, this, &InfoBar::deleteLater);

//	if (info.cancelButtonText.isEmpty()) {
		infoWidgetCloseButton->setAutoRaise(true);
		//infoWidgetCloseButton->setIcon(QIcon(QLatin1String(":/images/clear.png")));
		infoWidgetCloseButton->setIcon(QIcon::fromTheme("window-close"));
		infoWidgetCloseButton->setToolTip(tr("Close"));
		hbox->addWidget(infoWidgetCloseButton);
//	} else {
//		infoWidgetCloseButton->setText(info.cancelButtonText);
//		hbox->addWidget(infoWidgetCloseButton);
//	}

	//connect(infoWidget, SIGNAL(destroyed()), SLOT(widgetDestroyed()));
	//m_boxLayout->insertWidget(m_boxIndex, infoWidget);
		//m_infoWidgets << infoWidget;
}

InfoBar::~InfoBar()
{
	qDebug() << "Delete infobar";
}

void InfoBar::setIcon(const QIcon &icon)
{
	infoWidgetIcon->setPixmap(icon.pixmap(12,12));
	infoWidgetIcon->setSizePolicy(QSizePolicy::Maximum,QSizePolicy::Preferred);
	infoWidgetIcon->setVisible(true);
}

void InfoBar::setText(const QString &text)
{
	infoWidgetLabel->setText(text);
}

} // namespace ui
} // namespace qx
