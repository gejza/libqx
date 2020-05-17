#include <QtTest>

// add necessary includes here
#include <qx/console.h>
#include <qx/log.h>

class TestQx : public QObject
{
	Q_OBJECT

public:
	TestQx();
	~TestQx();

private slots:
	void initTestCase();
	void cleanupTestCase();
	void test_case1();
	void test_console();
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

void TestQx::test_case1()
{

}

void TestQx::test_console()
{
	qx::Console c;
	qInfo() << "test log";
}

QTEST_APPLESS_MAIN(TestQx)

#include "tst_testqx.moc"
