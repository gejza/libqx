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
	// 2*(2+2*(1+1))
	qx::vm::ContextStdOut ccon(nullptr);
	qx::vm::Ast ast(qx::vm::QObjectRef::create(this), &ccon);
	QVariant ret = ast.parse("2*(2+2*(1+1))")->eval(&ccon);
	QCOMPARE(ret, 12);
}

QTEST_APPLESS_MAIN(TestQx)

#include "tst_testqx.moc"
