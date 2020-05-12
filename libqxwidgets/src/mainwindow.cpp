#include "mainwindow.h"

#include <QDockWidget>
#include <QSettings>
#include <QScreen>

namespace qx {

MainWindow::MainWindow(QWidget *parent)
	: Super(parent)
{
	setDockOptions(dockOptions() | QMainWindow::GroupedDragging);
	setUnifiedTitleAndToolBarOnMac(true);
}

void MainWindow::readSettings(QSettings &settings)
{
	const QByteArray geometry = settings.value("geometry", QByteArray()).toByteArray();
	if (geometry.isEmpty()) {
		const QRect availableGeometry = screen()->availableGeometry();
		resize(availableGeometry.width() / 2, availableGeometry.height() / 2);
		move((availableGeometry.width() - width()) / 2,
			 (availableGeometry.height() - height()) / 2);
	} else {
		restoreGeometry(geometry);
	}
	const QByteArray wst = settings.value("windowState", QByteArray()).toByteArray();
	if (!wst.isEmpty()) {
		restoreState(wst);
	}
}

void MainWindow::writeSettings(QSettings& settings)
{
	settings.setValue("geometry", saveGeometry());
	settings.setValue("windowState", saveState());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
	QSettings settings;
	writeSettings(settings);
	Super::closeEvent(event);
}

QDockWidget *MainWindow::dockIt2(QWidget *widget, Qt::DockWidgetArea area)
{
	auto* dock = new QDockWidget(widget->windowTitle(), this);
	//dock->setAllowedAreas();
	dock->setWindowIcon(widget->windowIcon());
	dock->setObjectName(QString("%1dock").arg(widget->objectName()));
	dock->setWidget(widget);
	connect(widget, &QWidget::windowTitleChanged, dock, &QDockWidget::setWindowTitle);
	connect(widget, &QWidget::windowIconChanged, dock, &QDockWidget::setWindowIcon);
	addDockWidget(area, dock);
	return dock;
}

} // namespace qx
