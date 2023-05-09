#include "mainwindow.h"

#include <qx/ui/consolewidget.h>
#include <qx/log.h>
#include <qx/scriptengine.h>
#include <qx/objectpropertybrowser.h>
#include <QJSEngine>

MainWindow::MainWindow(qx::io::ConsoleTrait* trait, QWidget *parent)
	: Super(parent)
{
    auto* c = new qx::ui::ConsoleWidget(this);
    auto* eng = new qx::ScriptEngine(new QJSEngine(this), this);
	c->setTrait(trait);
	qx::Log::registerOutput(c, false);
	setCentralWidget(c);

//	auto* m_ctrl = new qx::ObjectPropertyBrowser(this);
//	dockIt2(m_ctrl, Qt::RightDockWidgetArea);
//	m_ctrl->setObject(c);

}

MainWindow::~MainWindow()
{
}



