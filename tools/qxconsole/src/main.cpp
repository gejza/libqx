#include "mainwindow.h"

#include <qx/log.h>
#include <qx/io/console.h>
#include <qx/console/history.h>
//#include <qx/vm/env.h>
//#include <qx/vm/context.h>
#include <qx/cl/cmdargs.h>
//#include <qx/script/env.h>
#include <qx/task/taskcontrol.h>
#include <qx/task/tasktimer.h>
#ifdef UNIXWATCHER_ENABLED
#include <qx/system/unixsignalwatcher.h>
#endif
#include <qx/vm/runnerjs.h>

#include <QApplication>
#include <QGraphicsView>
#include <QScreen>
#include <QStyle>
#include <QStyleFactory>
#include <QThread>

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



class WorkerThread : public QThread, public qx::task::TaskControl
{
	//Q_OBJECT
public:
	WorkerThread(qx::task::TaskInterface* ti);
	~WorkerThread();
	void run() override {
		_ti->setStatus("Running");
		for (int i=0;i < 2000;i++) {
			if (_ti->isCanceled()) {
				break;
			}
			if (i % 100 == 0) {
				qInfo() << "Steps" << i;
			}
			QThread::msleep(10);
			_ti->setProgress(i, 2000);
		}
		qInfo() << "Finished";
		_ti->setStatus("Finish");
	}
//signals:
	//void resultReady(const QString &s);
	qx::task::TaskInterface* _ti = nullptr;
};

WorkerThread::WorkerThread(qx::task::TaskInterface *ti)
	: _ti(ti)
{
	_ti->addref();
}

WorkerThread::~WorkerThread()
{
	_ti->deref();
}

void test(const QStringList&)
{
	qInfo() << "Task";
	qx::task::TaskTimer tc;
	WorkerThread nt(tc.iface());
	tc.start();
	nt.start();
    QEventLoop eloop;
#ifdef UNIXWATCHER_ENABLED
    QObject::connect(qx::system::UnixSignalWatcher::instance(), &qx::system::UnixSignalWatcher::unixSignal, &nt, [&](){
		tc.cancel();
    });
#endif
    QObject::connect(&nt, &QThread::finished, &eloop, &QEventLoop::quit);
    //QTimer::singleShot(5000, &eloop, &QEventLoop::quit);
//#ifdef UNIXSIGNALWATCHER

//#endif
	eloop.exec();
	tc.stop();
	qInfo() << "Total" << tc.toString();
}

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
#ifdef UNIXWATCHER_ENABLED
    QObject::connect(qx::system::UnixSignalWatcher::instance(), &qx::system::UnixSignalWatcher::unixSignal, [](int sig){
        qInfo() << "Catch signal" << sig;
    });
    qx::system::UnixSignalWatcher::instance()->watchForSignal(SIGINT);
    qx::system::UnixSignalWatcher::instance()->watchForSignal(SIGABRT);
    qx::system::UnixSignalWatcher::instance()->watchForSignal(SIGTERM);
    qx::system::UnixSignalWatcher::instance()->watchForSignal(SIGQUIT);
    qx::system::UnixSignalWatcher::instance()->watchForSignal(SIGHUP);
#endif
    if (parser.process()) {
		return EXIT_FAILURE;
	}

	qx::Log::setLevel("qx.vm", QtDebugMsg);


	qx::io::Console c;
    auto* r = new qx::vm::RunnerJS(&c);
    r->init();
    c.setRunner(r);
    auto* h = new qx::console::History(&a);
    h->setFile(qx::console::History::fileHistoryPath(".qx_history"));
    c.setHistory(h);
//	QObject::connect(&c, &qx::Console::onObjRef, [](const qx::vm::ObjRef& ref){
//		show(ref);
//	});
    //qx::io::ScriptTrait scriptTrait;
    //ENV qx::script::Env env;
    //ENV env.registerObject("app", &a);
    //ENV env.registerObject("con", &c);
    //qx::io::ConsoleTraitAliases cta(&scriptTrait);
    //cta.addCmd("task", test);
    //c.setTrait(&cta);

	//qx::vm::NamespaceRef::global()->registerObject("app", &a);
	//qx::vm::NamespaceRef::global()->registerObject("con", &c);
    QApplication::setStyle(QStyleFactory::create("Fusily"));
    QApplication::setPalette(QApplication::style()->standardPalette());

	MainWindow* w = nullptr;
	if (parser.positionalArgumentList.isEmpty()) {
		if (uiopt) {
            w = new MainWindow(h);
            w->con->setRunner(r);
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
    c.process(false);
	//a.dumpObjectInfo();
	return a.exec();
}


