#include "mainwindow.h"

#include <qx/log.h>
#include <qx/console.h>
#include <qx/cmdline.h>
#include <qx/vm/env.h>
#include <qx/vm/context.h>

#include <QApplication>
#include <QScreen>

//Q_DECLARE_METATYPE(QScreen)

int main(int argc, char *argv[])
{
	qx::CmdLine parser;
	parser.setApplicationDescription("Qx Console");

	qx::Log::init();
	QCoreApplication::setOrganizationName("gejza.net");
	QCoreApplication::setApplicationName("qxconsole");
	QCoreApplication::setApplicationVersion("0.1.0");

	//parser.setApplicationDescription("Description: This is example of console application");

	qx::Log::addOptions(parser);
	auto uiopt = parser.addOption("ui");

	QApplication a(argc, argv);
	qRegisterMetaType<QScreen*>();

	if (parser.process()) {
		return EXIT_FAILURE;
	}

	qx::Log::setLevel("qx.vm", QtDebugMsg);
	qx::Console c;
	qx::Log::registerOutput(&c);
	qx::vm::Env::instance()->registerObject("app", &a);
	qx::vm::Env::instance()->registerObject("con", &c);
	MainWindow* w = nullptr;
	if (parser.positionalArgumentList.isEmpty()) {
		if (uiopt.count()) {
			w = new MainWindow();
			w->show();
		}
		c.grabInput();
	}
	else {
		c.exec(parser.positionalArgumentList.join(' '));
		//qx::vm::ContextStdOut cctx(nullptr);
		//qx::vm::Env::instance()->runCmd(parser.positionalArgumentList.join(' '), &cctx);
	}
	c.process(true);
	//a.dumpObjectInfo();
	return a.exec();
}
