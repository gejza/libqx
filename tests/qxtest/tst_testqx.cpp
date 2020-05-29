#include <QtTest>

// add necessary includes here
#include <qx/console.h>
#include <qx/log.h>
#include <qx/vm/context.h>
#include <qx/vm/ast.h>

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
	qx::vm::Ast ast(qx::vm::QObjectRef::create(this), &ccon);
	ast.is_incomplete = true;
	ast.parse("");
	QString pref = ast.remainStr();
	QStringList pp = ast.complete(pref);
	qInfo() << pp;
	ast.run();
}

QTEST_APPLESS_MAIN(TestQx)

#include "tst_testqx.moc"
