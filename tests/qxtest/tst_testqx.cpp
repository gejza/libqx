#include <QtTest>

// add necessary includes here
#include <qx/console.h>
#include <qx/log.h>
#include <qx/vm/context.h>
#include <qx/vm/ast.h>

class Test : public QObject
{
	Q_OBJECT
	Q_PROPERTY(int fourfive READ fourfive CONSTANT)
public:
	Q_INVOKABLE QString aaa(int aa, int bb);
	Q_INVOKABLE int count(const QString& str) const;
	int fourfive() const {return 45;}
};

class TestQx : public QObject
{
	Q_OBJECT

public:
	TestQx();
	~TestQx();

	qx::vm::ContextStdOut ccon;
	qx::vm::ObjRefT<qx::vm::NamespaceRef> ns;

	qx::vm::ObjRef parse(const QString& str);
	QStringList comp(const QString& str);

private slots:
	void initTestCase();
	void cleanupTestCase();
	void test_eval();
	void test_eval_data();
	void test_complete();
};

TestQx::TestQx() : ccon(nullptr)
{
}

TestQx::~TestQx()
{

}

qx::vm::ObjRef TestQx::parse(const QString &str)
{
	qx::vm::Ast ast(ns.data(), &ccon);
	return ast.parse(str);
}

QStringList TestQx::comp(const QString &str)
{
	qx::vm::Ast ast(ns.data(), &ccon);
	return ast.parse(str, true)->ls("");
}

void TestQx::initTestCase()
{
	qx::Log::init();
	qx::Log::setLevel("qx.vm", QtDebugMsg);
	auto* tst = new Test();
	tst->setParent(this);
	ns = new qx::vm::NamespaceRef();
	ns->objs.insert("test", qx::vm::QObjectRef::create(tst));
}

void TestQx::cleanupTestCase()
{

}

void TestQx::test_eval()
{
	QFETCH(QString, cmd);
	QFETCH(QString, result);
	QVariant ret = parse(cmd)->eval(&ccon);
	QCOMPARE(ret.toString(), result);
}

void TestQx::test_eval_data()
{
	QTest::addColumn<QString>("cmd");
	QTest::addColumn<QString>("result");

	QTest::newRow("math exp") << "2*(2+2*(1+1))" << "12";
	QTest::newRow("property") << "3*test.fourfive-45" << "90";
	QTest::newRow("call script") << "10+{{5+5}}" << "20";
	QTest::newRow("callfnc") << "test.aaa(2,3)" << "aa:2-bb:3";
	QTest::newRow("string arg") << "test.count('eeee')" << "4";
}

void TestQx::test_complete()
{
//	QStringList r2 = comp("");
//	qInfo() << r2;
//	QCOMPARE(r2, QStringList());
}



QString Test::aaa(int aa, int bb)
{
	return QString("aa:%1-bb:%2").arg(aa).arg(bb);
}

int Test::count(const QString &str) const
{
	return str.size();
}

QTEST_GUILESS_MAIN(TestQx)

#include "tst_testqx.moc"
