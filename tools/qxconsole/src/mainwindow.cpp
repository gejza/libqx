#include "mainwindow.h"

#include <qx/ui/consolewidget.h>
#include <qx/log.h>
#include <qx/scriptengine.h>

MainWindow::MainWindow(QWidget *parent)
	: Super(parent)
{
	auto* c = new qx::ui::ConsoleWidget(this);
	auto* eng = new qx::ScriptEngine(this);
	c->setEngine(eng);
	qx::Log::registerOutput(c);
	setCentralWidget(c);
}

MainWindow::~MainWindow()
{
}

