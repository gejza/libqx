#include "mainwindow.h"

#include <qx/log.h>
#include <qx/console.h>
#include <qx/cmdline.h>
#include <qx/vm/env.h>
#include <qx/vm/context.h>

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

struct AA
{
	AA(int n) {
		nn = n;
		printf("init %d\n", n);
	}
	~AA() {
		printf("init %d\n", nn);
	}
	int nn;
};

static AA a(2000);
static AA b(101);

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
	qx::CmdLine parser;
	parser.setApplicationDescription("Qx Console");

	qx::Log::init();
	QCoreApplication::setOrganizationName("gejza.net");
	QCoreApplication::setApplicationName("qxconsole");
	QCoreApplication::setApplicationVersion("0.1.0");

	QMetaProperty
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
//	QObject::connect(&c, &qx::Console::onObjRef, [](const qx::vm::ObjRef& ref){
//		show(ref);
//	});
	qx::Log::registerOutput(&c);
	qx::vm::NamespaceRef::global()->registerObject("app", &a);
	qx::vm::NamespaceRef::global()->registerObject("con", &c);
	MainWindow* w = nullptr;
	if (parser.positionalArgumentList.isEmpty()) {
		if (uiopt.count()) {
			w = new MainWindow();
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
