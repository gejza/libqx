#include "mainwindow.h"

#include <qx/ui/consolewidget.h>
#include <qx/log.h>

MainWindow::MainWindow(QWidget *parent)
	: Super(parent)
{
	auto* c = new qx::ui::ConsoleWidget(this);
	qx::Log::registerOutput(c);
	setCentralWidget(c);
}

MainWindow::~MainWindow()
{
}

