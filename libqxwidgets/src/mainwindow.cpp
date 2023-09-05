#include "mainwindow.h"

#include <QDockWidget>
#include <QSettings>
#include <QScreen>
#include <QCoreApplication>
#include <QTimer>
#include <QDebug>

namespace qx {

MainWindow::MainWindow(QWidget *parent)
	: Super(parent)
{
	setWindowTitle(QCoreApplication::applicationName());
	setDockOptions(dockOptions() | QMainWindow::GroupedDragging);
	setUnifiedTitleAndToolBarOnMac(true);
	QTimer::singleShot(0, this, &MainWindow::init);
}

void MainWindow::init()
{
    readSettings(appSettings());
}

void MainWindow::readSettings(QSettings &settings)
{
	qInfo() << "Read settings from" << settings.fileName();
	const QByteArray geometry = settings.value("geometry", QByteArray()).toByteArray();
	if (geometry.isEmpty()) {
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
		const QRect availableGeometry = screen()->availableGeometry();
		resize(availableGeometry.width() / 2, availableGeometry.height() / 2);
		move((availableGeometry.width() - width()) / 2,
			 (availableGeometry.height() - height()) / 2);
#endif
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
	qInfo() << "Write settings to" << settings.fileName();
	settings.setValue("geometry", saveGeometry());
	settings.setValue("windowState", saveState());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    writeSettings(appSettings());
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

QSettings &MainWindow::appSettings()
{
    static QSettings pref;
    return pref;
}

} // namespace qx
