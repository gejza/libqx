#include "mainwindow.h"

#include <qx/ui/consolewidget.h>
#include <qx/log.h>
//#include <qx/scriptengine.h>
#include <qx/objectpropertybrowser.h>
#include <QJSEngine>
#include <QTimer>

MainWindow::MainWindow(qx::console::History* history, QWidget *parent)
	: Super(parent)
{
    auto* c = new qx::ui::ConsoleWidget(this);
    c->setHistory(history);
    //auto* eng = new qx::ScriptEngine(new QJSEngine(this), this);
    //c->setTrait(trait);
	qx::Log::registerOutput(c, false);
	setCentralWidget(c);

//	auto* m_ctrl = new qx::ObjectPropertyBrowser(this);
//	dockIt2(m_ctrl, Qt::RightDockWidgetArea);
//	m_ctrl->setObject(c);

    auto* t = new QTimer(this);
    connect(t, &QTimer::timeout, this, [](){
        qWarning() << "Nejakej warn";
        qInfo() << "info";
    });
    t->start(2500);
}

MainWindow::~MainWindow()
{
}



