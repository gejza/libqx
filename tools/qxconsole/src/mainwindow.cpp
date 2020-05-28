#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <qx/ui/consolewidget.h>
#include <qx/log.h>
#include <qx/scriptengine.h>
#include <qx/objectpropertybrowser.h>

MainWindow::MainWindow(QWidget *parent)
	: Super(parent), ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	auto* c = new qx::ui::ConsoleWidget(this);
	auto* eng = new qx::ScriptEngine(this);
	c->setEngine(eng);
	qx::Log::registerOutput(c);
	setCentralWidget(c);

	auto* m_ctrl = new qx::ObjectPropertyBrowser(this);
	dockIt2(m_ctrl, Qt::RightDockWidgetArea);
	m_ctrl->setObject(c);

}

MainWindow::~MainWindow()
{
	delete ui;
}

