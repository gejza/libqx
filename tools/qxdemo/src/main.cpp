#include "mainwindow.h"

#include <qx/log.h>

#include <QApplication>

int main(int argc, char *argv[])
{
	qx::Log::init();
	QCoreApplication::setOrganizationName("gejza.net");
	QCoreApplication::setApplicationName("qxdemo");
	QCoreApplication::setApplicationVersion("0.1.0");

	//parser.setApplicationDescription("Description: This is example of console application");

	QApplication a(argc, argv);

	MainWindow w;
	w.show();
	return a.exec();
}
