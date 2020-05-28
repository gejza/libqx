#include <QtTest>

// add necessary includes here
#include <qx/console.h>
#include <qx/log.h>
#include <qx/vm/context.h>

class TestQx : public QObject
{
	Q_OBJECT

public:
	TestQx();
	~TestQx();

private slots:
	void initTestCase();
	void cleanupTestCase();
	void test_vmcontext();
};

TestQx::TestQx()
{

}

TestQx::~TestQx()
{

}

void TestQx::initTestCase()
{
	qx::Log::init();
}

void TestQx::cleanupTestCase()
{

}

void TestQx::test_vmcontext()
{
	qx::vm::ContextStdOut ccon(nullptr);
	qx::vm::ContextVm ctx(qx::vm::ObjRef::fromObject(this), &ccon);
	ctx.t.is_incomplete = true;
	ctx.parse("");
	QString pref = ctx.t.remainStr();
	QStringList pp = ctx.complete(pref);
	qInfo() << pp;
	ctx.run();
}

QTEST_APPLESS_MAIN(TestQx)

#include "tst_testqx.moc"
