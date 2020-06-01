#include <QtTest>

// add necessary includes here
#include <qx/console.h>
#include <qx/log.h>
#include <qx/vm/context.h>
#include <qx/vm/ast.h>

class Test : public QObject
{
	Q_OBJECT

public:
	Q_INVOKABLE QString aaa(int aa, int bb);
};

class TestQx : public QObject
{
	Q_OBJECT

public:
	TestQx();
	~TestQx();

	qx::vm::ContextStdOut ccon;
	Test* tst = nullptr;

	qx::vm::ObjRef parse(const QString& str);
	QStringList comp(const QString& str);

private slots:
	void initTestCase();
	void cleanupTestCase();
	void test_vmcontext();
};

TestQx::TestQx() : ccon(nullptr)
{
	tst = new Test();
	tst->setParent(this);
}

TestQx::~TestQx()
{

}

qx::vm::ObjRef TestQx::parse(const QString &str)
{
	qx::vm::Ast ast(qx::vm::QObjectRef::create(tst), &ccon);
	return ast.parse(str);
}

QStringList TestQx::comp(const QString &str)
{
	qx::vm::Ast ast(qx::vm::QObjectRef::create(tst), &ccon);
	return ast.parse(str, true)->ls("");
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
	QVariant ret = parse("2*(2+2*(1+1))")->eval(&ccon);
	QCOMPARE(ret, 12);

	auto fnc = parse("aaa(2,3)");
	QCOMPARE(fnc->childCount(), 2);
	ret = fnc->eval(&ccon);
	QCOMPARE(ret, "aa:2-bb:3");

	QStringList r2 = comp("");
	qInfo() << r2;
	QCOMPARE(r2, QStringList());
}



QString Test::aaa(int aa, int bb)
{
	return QString("aa:%1-bb:%2").arg(aa).arg(bb);
}

QTEST_APPLESS_MAIN(TestQx)

#include "tst_testqx.moc"
