#include "mainwindow.h"

#include <qx/ui/consolewidget.h>
#include <qx/log.h>
//#include <qx/scriptengine.h>
//#include <qx/objectpropertybrowser.h>

#include <qx/ui/infobar.h>
#include <qx/ui/widget2.h>
#include <qx/code/codeeditor.h>

#include <QDateTime>
#include <QMenuBar>

MainWindow::MainWindow(QWidget *parent)
	: Super(parent)
{

    auto* cw =  new qx::ui::ConsoleWidget(this);
	//auto* eng = new qx::ScriptEngine(this);
	//c->setEngine(eng);
    qx::Log::registerOutput(cw, false);
    con = cw;
	setCentralWidget(con);

    dockIt2(new qx::ui::ConsoleWidget(this), Qt::RightDockWidgetArea);
    //con = new qx::ui::Widget2(this);
    //setCentralWidget(con);
//	QVBoxLayout* info_layout = new QVBoxLayout(w);
//	info_layout->setMargin(0);
//	info_layout->setSpacing(0);
//	info_layout->addStretch(1);
//	m_boxLayout = con->layout;
    auto* code = new qx::code::CodeEditor(this);
    dockIt2(code, Qt::RightDockWidgetArea);

//	auto* m_ctrl = new qx::ObjectPropertyBrowser(this);
//	dockIt2(m_ctrl, Qt::RightDockWidgetArea);
//	m_ctrl->setObject(c);

	QMenuBar* mb = new QMenuBar(this);
	QMenu* m = mb->addMenu(tr("Main"));
	setMenuBar(mb);

	QAction* a1 = m->addAction(tr("Add msg"));
	connect(a1, &QAction::triggered, this, &MainWindow::addMessage);
}

MainWindow::~MainWindow()
{
}

void MainWindow::addMessage()
{
	con->addMessage(tr("Info message with %1 close").arg(QDateTime::currentDateTime().toString()), QIcon::fromTheme("document-new"));
}

