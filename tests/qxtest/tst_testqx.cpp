#include <QtTest>

// add necessary includes here
#include <qx/io/console.h>
#include <qx/log.h>
#include <qx/utils.h>

#include <qx/dobject.h>

#include <qx/cl/parser.h>
#include <qx/cl/cmds.h>
#include <qx/cl/command.h>

#include <qx/di/mixin.h>
#include <qx/di/traits.h>

#include <qx/io/lineblock.h>
#include <qx/io/printout.h>

class TestQx : public QObject
{
	Q_OBJECT

public:
	TestQx();
	~TestQx();

private slots:
	void initTestCase();
	void cleanupTestCase();

	void test_utils_parsecsvline();
	void test_utils_rate();

	void test_cl_parser();
	void test_cl_parser2();
	void test_cl_args();
	void test_arg_command();

	void test_dobject();

	void test_di_mixin();

	void test_lineformater();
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

void TestQx::test_utils_parsecsvline()
{
	QCOMPARE(qx::Utils::parseCsvLine(" 1 , 1 ", 0), QStringList({"1","1"}));
	QCOMPARE(qx::Utils::parseCsvLine(" \"aaa\"  ", 0), QStringList({"aaa"}));
	// empty
	QCOMPARE(qx::Utils::parseCsvLine("1,,", 0), QStringList({"1",""}));

	QCOMPARE(qx::Utils::parseCsvLine(" 23 , tt tt, \"str , with \", a", 0),  QStringList({"23","tt tt", "str , with ", "a"}));

	//QTest::ignoreMessage(QtWarningMsg, QRegularExpression(".*"));
	QCOMPARE(qx::Utils::parseCsvLine(" a , \" ", 0), QStringList({"a"}));
}

void TestQx::test_utils_rate()
{
	qx::RateCalc rc;
	rc.setMaxTime(100);
	for (int i=0;i < 10;++i) {
		rc.addDiff(10);
	}
	QCOMPARE(rc.rate().timePerNum(), 10);
	for (int i=0;i < 10;++i) {
		rc.addDiff(20);
	}
	QCOMPARE(rc.rate().timePerNum(), 20);
}

void TestQx::test_cl_parser()
{
	qx::cl::CmdArgs parser;
	parser.setDescription("Qx Console");
	int nverb = 0;
	parser.addCountOption("verbose", &nverb).setShortName('v').setDescription("Verbose Level");
	QString db_opt = "emb5";
	parser.addValueOption("d,db", &db_opt).setValueName("dir");
	QCOMPARE(parser.process(QString("test -vvv --db=data2.aaa").split(' ')), 0);
	QCOMPARE(nverb, 3);
	QCOMPARE(db_opt, "data2.aaa");
}

void TestQx::test_cl_parser2()
{
	qx::cl::CmdArgs parser;
	parser.setDescription("Qx Console");
	int dbgn = 0;
	parser.addOptions()
			("debug", 'd', &dbgn, "debug option");

	//auto verb = parser.addOption("verbose").addShortName('v').setDescription("Verbose Level");
	QCOMPARE(parser.process(QString("test -ddd").split(' ')), 0);
	QCOMPARE(dbgn, 3);
	//QCOMPARE(verb.count(), 3);
}

void TestQx::test_cl_args()
{
	qx::cl::CmdArgs parser;
	QString name, value;
	parser.addArgument("name", &name);
	parser.addArgument("value", &value);
	QStringList l1, l2;
	parser.addArgument("l1", &l1);
	parser.addArgument("l2", &l2);

	QCOMPARE(parser.process(QString("test v1 v2 a b c -- a b c").split(' ')), 0);
	QCOMPARE(name, "v1");
	QCOMPARE(value, "v2");
	QCOMPARE(l1, (QStringList{"a", "b", "c"}));
	QCOMPARE(l2, (QStringList{"a", "b", "c"}));

}

void TestQx::test_arg_command()
{
	qx::cl::Cmds cmds;
	auto* cmd = new qx::cl::Command("info");
	cmds.addList("")->addCommand(cmd);
	auto* c = cmds.parse(QString("test info").split(' '));

	//auto verb = parser.addOption("verbose").addShortName('v').setDescription("Verbose Level");
	//QVERIFY_EXCEPTION_THROWN(parser.process(QString("test info").split(' ')), std::logic_error);
	//QCOMPARE(parser.process(QString("test info").split(' ')), cmd);
	QCOMPARE(c, cmd);
}

void TestQx::test_dobject()
{
	qx::DObject d;
	d.setProperty("aaa", 4);
	d.setProperty(23, "rrr");
	QByteArray dp = d.pack();
	qx::DObject d2 = qx::DObject::unpack(dp);
	QCOMPARE(d2.prop("aaa"), 4);
	QCOMPARE(d2.prop(23), "rrr");
}

class TestVarTraits : public qx::di::Traits
{
public:
	QVariantMap props;

	int propertyCount() const Q_DECL_OVERRIDE {return props.size();}
	QString propertyName(int i) const Q_DECL_OVERRIDE {return props.keys().at(i);}
	QVariant propertyValue(int i) const Q_DECL_OVERRIDE {return props.value(propertyName(i));}
};

void TestQx::test_di_mixin()
{
	qx::di::Mixin m;
	auto* t1 = new TestVarTraits();
	t1->props.insert("aaa", 1);
	t1->props.insert("bbb", 2);
	m.addTraits(t1);
	auto* t2 = new TestVarTraits();
	t2->props.insert("ccc", 3);
	t2->props.insert("ddd", 4);
	m.addTraits(t2);

	qx::di::Mixin::Iterator it(m);
	while (it.next()) {
		qInfo() << it.key() << it.value();
	}
}

void TestQx::test_lineformater()
{
	qx::io::LineBlockList bl;
	bl.addString("|I|")->setForegroundColor(Qt::cyan)._margin = 2;
	bl.addProgress(23,56,0);
	bl.addString("mag")->setBackgroundColor(Qt::magenta)._margin = 5;
	int tw = qx::io::PrintOut::global().terminalWidth(qx::io::PrintOut::Channel::StdOut);
	qInfo() << "Term width" << tw;
	QString n = bl.toString(qx::io::LineBlock::RenderFormat::Plain, tw, qx::io::LineBlock::RenderOptions());
	qx::io::PrintOut::global().writeToStdOutLn(qx::io::PrintOut::Channel::StdOut, n);
	n = bl.toString(qx::io::LineBlock::RenderFormat::AnsiEscape, tw, qx::io::LineBlock::RenderOptions());
	qx::io::PrintOut::global().writeToStdOutLn(qx::io::PrintOut::Channel::StdOut, n);
	//qInfo() << n;
	//QCOMPARE(n.size(), 6);
}

QTEST_GUILESS_MAIN(TestQx)

#include "tst_testqx.moc"
