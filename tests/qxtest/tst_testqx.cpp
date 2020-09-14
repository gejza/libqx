#include <QtTest>

// add necessary includes here
#include <qx/cmdline.h>
#include <qx/console.h>
#include <qx/log.h>
#include <qx/utils.h>

#include <qx/cl/parser.h>
#include <qx/cl/cmds.h>
#include <qx/cl/command.h>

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

	void test_arg_parser();
	void test_cl_parser();
	void test_arg_parser2();
	void test_cl_parser2();
	void test_arg_command();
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

void TestQx::test_arg_parser()
{
	qx::CmdLine parser;
	parser.setApplicationDescription("Qx Console");
	int nverb = 0;
	parser.addCountOption("verbose", &nverb).setShortName('v').setDescription("Verbose Level");
	QString db_opt = "emb5";
	parser.addValueOption("db", &db_opt).setValueName("dir").setShortName('d');
	QCOMPARE(parser.process(QString("test -vvv --db=data2.aaa").split(' ')), 0);
	QCOMPARE(nverb, 3);
	QCOMPARE(db_opt, "data2.aaa");
}

void TestQx::test_cl_parser()
{
	qx::cl::CmdArgs parser;
	parser.setDescription("Qx Console");
	int nverb = 0;
	parser.addCountOption("verbose", &nverb).setShortName('v').setDescription("Verbose Level");
	QString db_opt = "emb5";
	parser.addValueOption("db", &db_opt).setValueName("dir").setShortName('d');
	QCOMPARE(parser.process(QString("test -vvv --db=data2.aaa").split(' ')), 0);
	QCOMPARE(nverb, 3);
	QCOMPARE(db_opt, "data2.aaa");
}

void TestQx::test_arg_parser2()
{
	qx::CmdLine parser;
	parser.setApplicationDescription("Qx Console");
	int dbgn = 0;
	parser.addOptions()
			("debug", 'd', &dbgn, "debug option");

	//auto verb = parser.addOption("verbose").addShortName('v').setDescription("Verbose Level");
	QCOMPARE(parser.process(QString("test -ddd").split(' ')), 0);
	QCOMPARE(dbgn, 3);
	//QCOMPARE(verb.count(), 3);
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

void TestQx::test_arg_command()
{
	qx::cl::Cmds cmds;
	auto* cmd = new qx::cl::Command("info");
	cmds.addCommand(cmd);
	auto* c = cmds.parse(QString("test info").split(' '));

	//auto verb = parser.addOption("verbose").addShortName('v').setDescription("Verbose Level");
	//QVERIFY_EXCEPTION_THROWN(parser.process(QString("test info").split(' ')), std::logic_error);
	//QCOMPARE(parser.process(QString("test info").split(' ')), cmd);
	QCOMPARE(c, cmd);
}

QTEST_GUILESS_MAIN(TestQx)

#include "tst_testqx.moc"
