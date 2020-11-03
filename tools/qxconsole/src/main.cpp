#include "mainwindow.h"

#include <qx/log.h>
#include <qx/io/console.h>
#include <qx/vm/env.h>
#include <qx/vm/context.h>
#include <qx/cl/cmdargs.h>
#include <qx/script/env.h>

#include <QApplication>
#include <QGraphicsView>
#include <QScreen>

//#include <QGVScene.h>

//Q_DECLARE_METATYPE(QScreen)

//QGVNode* show(const qx::vm::ObjRef& ref, QGVScene* scene)
//{
//	QGVNode* ret = scene->addNode(ref->displayName());
//	for (int i=0;i < ref->childCount();++i) {
//		QGVNode* chn = show(ref->child(i), scene);
//		scene->addEdge(ret, chn);
//	}
//	return ret;
//}

//void show(const qx::vm::ObjRef& ref)
//{
////	QGVScene* sc = new QGVScene("graph");
////	show(ref, sc);
////	QGraphicsView* view = new QGraphicsView;
////	view->setScene(sc);

//	//Layout scene
//	sc->applyLayout();

//	//Fit in view
//	view->fitInView(sc->sceneRect(), Qt::KeepAspectRatio);
//	view->setWindowModality(Qt::ApplicationModal);
//	view->show();
//	//QEventLoop eloop;
//	//QObject::connect(view, &QWidget::close)
//}

int main(int argc, char *argv[])
{
	qx::cl::CmdArgs parser;
	parser.setApplicationDescription("Qx Console");

	qx::Log::init();
	QCoreApplication::setOrganizationName("gejza.net");
	QCoreApplication::setApplicationName("qxconsole");
	QCoreApplication::setApplicationVersion("0.1.0");

	//parser.setApplicationDescription("Description: This is example of console application");

	qx::Log::addOptions(parser);
	bool uiopt = false;
	parser.addOption("ui", &uiopt, "Show gui");

	QApplication a(argc, argv);
	qRegisterMetaType<QScreen*>();

	if (parser.process()) {
		return EXIT_FAILURE;
	}

	qx::Log::setLevel("qx.vm", QtDebugMsg);
	qx::io::Console c;
//	QObject::connect(&c, &qx::Console::onObjRef, [](const qx::vm::ObjRef& ref){
//		show(ref);
//	});
	qx::Log::registerOutput(&c, true);
	qx::script::Env env;
	env.registerObject("app", &a);
	env.registerObject("con", &c);
	c.setTrait(&env);

	//qx::vm::NamespaceRef::global()->registerObject("app", &a);
	//qx::vm::NamespaceRef::global()->registerObject("con", &c);
	MainWindow* w = nullptr;
	if (parser.positionalArgumentList.isEmpty()) {
		if (uiopt) {
			w = new MainWindow(&env);
			w->show();
		}
		else {
			a.setQuitOnLastWindowClosed(false);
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
