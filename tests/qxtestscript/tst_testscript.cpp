#include <QtTest>

// add necessary includes here
#include <qx/io/console.h>
#include <qx/log.h>
#include <qx/vm/context.h>
#include <qx/vm/ast.h>
#include <qx/vm/env.h>
#include <qx/utils.h>

class Test2 : public QObject
{
	Q_OBJECT
	Q_PROPERTY(int fourtwo READ fourtwo CONSTANT)
public:
	int fourtwo() const {return 42;}
};

class Test : public QObject
{
	Q_OBJECT
	Q_PROPERTY(int fourfive READ fourfive CONSTANT)
	Q_PROPERTY(Test2* test2 READ test2)
public:
	Q_INVOKABLE QString aaa(int aa, int bb);
	Q_INVOKABLE int count(const QString& str) const;
	Q_INVOKABLE int noparam();
	int fourfive() const {return 45;}
	Test2* test2() {
		if (!tst2) {
			tst2 = new Test2;
			tst2->setParent(this);
		}
		return tst2;
	}
	Test2* tst2 = nullptr;
};

class TestScript : public QObject
{
	Q_OBJECT

public:
	TestScript();
	~TestScript();

	qx::vm::ContextStdOut ccon;
	qx::vm::ObjRefT<qx::vm::NamespaceRef> ns;

	qx::vm::ObjRef parse(const QString& str);

private slots:
	void initTestCase();
	void cleanupTestCase();
	void test_scanner();
	void test_eval();
	void test_eval_data();
	void test_complete();
	void test_help();
	void test_types();
};

TestScript::TestScript() : ccon(nullptr)
{
}

TestScript::~TestScript()
{

}

qx::vm::ObjRef TestScript::parse(const QString &str)
{
	qx::vm::Ast ast(ns.data(), &ccon);
	return ast.parse(str);
}

void TestScript::initTestCase()
{
	qx::Log::init();
	qx::Log::setLevel("qx.vm", QtDebugMsg);
	auto* tst = new Test();
	tst->setParent(this);
	ns = new qx::vm::NamespaceRef();
	ns->registerObject("test", tst);
}

void TestScript::cleanupTestCase()
{

}

void TestScript::test_scanner()
{
	qx::vm::Scanner sc;
	sc = "3*test.fourfive-'ss ss+34' ";
	QCOMPARE(sc.shift(), qx::vm::Type::Number);
	QCOMPARE(sc.shift(), qx::vm::Type::Operator);
	QCOMPARE(sc.shift(), qx::vm::Type::Name);
	QCOMPARE(sc.str(), "test");
	QCOMPARE(sc.shift(), qx::vm::Type::Dot);
	QCOMPARE(sc.shift(), qx::vm::Type::Name);
	QCOMPARE(sc.shift(), qx::vm::Type::Operator);
	QCOMPARE(sc.shift(), qx::vm::Type::String);
	QCOMPARE(sc.str(), "ss ss+34");
	sc = "test.";
	sc._incomplete = true;
	QCOMPARE(++sc, qx::vm::Type::Name);
	QCOMPARE(++sc, qx::vm::Type::Dot);
	QCOMPARE(++sc, qx::vm::Type::Unfinished);
}

void TestScript::test_eval()
{
	QSKIP("Test requires fixed qt script");
	QFETCH(QString, cmd);
	QFETCH(QString, result);
	QVariant ret = parse(cmd)->eval(&ccon);
	QCOMPARE(ret.toString(), result);
}

void TestScript::test_eval_data()
{
	QTest::addColumn<QString>("cmd");
	QTest::addColumn<QString>("result");

	QTest::newRow("math exp") << "2*(2+2*(1+1))" << "12";
	QTest::newRow("property") << "3*test.fourfive-45" << "90";
	QTest::newRow("call script") << "10+{{5+5}}" << "20";
	QTest::newRow("callfnc") << "test.aaa(2,3)" << "aa:2-bb:3";
	QTest::newRow("string arg") << "test.count('eeee')" << "4";
	QTest::newRow("noparam call") << "test.noparam" << "5";
}

void TestScript::test_complete()
{
	//QString cmd = "test.a";
	{
		qx::vm::Ast ast(ns.data(), &ccon);
		qx::vm::ObjRef r = ast.parse("test.", true);
		qInfo() << r;
		QStringList cl = r->lsm("a");
		QCOMPARE(cl, QStringList{"aaa"});
	}
	{
		qx::vm::Ast ast(ns.data(), &ccon);
		qx::vm::ObjRef r = ast.parse("", true);
		qInfo() << r;
		QStringList cl = r->lsm("t");
		QCOMPARE(cl, QStringList{"test"});
	}

//	QStringList r2 = comp("");
//	qInfo() << r2;
	//	QCOMPARE(r2, QStringList());
}

void TestScript::test_help()
{
	QSKIP("Test requires fixed qt script");
	QString cmd = "test.aaa?";
	qx::vm::ObjRef r = parse(cmd);
	qInfo() << r->dumpAll();
	QVariant ret = r->eval(&ccon);

}

void TestScript::test_types()
{
	auto* t = new Test;
	qx::vm::ObjRefT<qx::vm::QObjectRef> tt(new qx::vm::QObjectRef(t));
	int ipt2 = tt->metaObject()->indexOfProperty("test2");
	QMetaProperty pp = tt->metaObject()->property(ipt2);
	const QMetaObject *mto = QMetaType::metaObjectForType(pp.userType());
	QCOMPARE(mto, &Test2::staticMetaObject);

}

QString Test::aaa(int aa, int bb)
{
	return QString("aa:%1-bb:%2").arg(aa).arg(bb);
}

int Test::count(const QString &str) const
{
	return str.size();
}

int Test::noparam()
{
	return 5;
}

QTEST_GUILESS_MAIN(TestScript)

#include "tst_testscript.moc"
