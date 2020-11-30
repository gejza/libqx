#include <QtTest>

#include <qx/db/dbenv.h>
#include <qx/db/dbtablemodel.h>
#include <qx/utils.h>

class TestQxDb : public QObject
{
	Q_OBJECT

public:
	TestQxDb();
	~TestQxDb();

private slots:
	void initTestCase();
	void cleanupTestCase();
	void test_basic_setget();
	void bench_small();
	void test_model();
	void test_trx();
	void test_bulk();
private:
	void reopendb();

	qx::db::DbEnv* db = nullptr;
	QTemporaryDir db_dir;
};

TestQxDb::TestQxDb()
{
	if (qgetenv("NOCLEAN").toInt()) {
		db_dir.setAutoRemove(false);
	}
}

TestQxDb::~TestQxDb()
{

}

void TestQxDb::reopendb()
{
	if (db) {
		delete db;
		db = nullptr;
	}
	Q_ASSERT(db_dir.isValid());
	db = new qx::db::DbEnv(true, this);
	//_db2.registerDb(21, "freevideo.db");
	db->registerDb(1, "main.db", qx::db::DbEnv::DbType::BTree);
	db->registerDb(2, "cfg.db", qx::db::DbEnv::DbType::BTree);
	db->registerSequence(1, 2, "tag-seq", 200);
	QVERIFY(db->open(db_dir.path()));
}

void TestQxDb::initTestCase()
{
	//db_dir.setAutoRemove(false);
	reopendb();
}

void TestQxDb::cleanupTestCase()
{

}

namespace {
QByteArray randomData(int min, int max)
{
	int size = QRandomGenerator::global()->bounded(min, max);
	QByteArray ret;
	ret.resize(size);
	QRandomGenerator::global()->generate(ret.begin(), ret.end());
	return ret;
}
}

void TestQxDb::test_basic_setget()
{
	reopendb();
	QByteArray d = randomData(100, 200);
	quint32 p = QRandomGenerator::global()->bounded(10000);
	db->put(1, qx::pack((quint32)p), d);
	reopendb();
	QByteArray d2 = db->get(1, qx::pack((quint32)p), true);
	QCOMPARE(d2, d);
}

void TestQxDb::bench_small()
{
	QBENCHMARK {
		QByteArray d = randomData(100, 200);
		quint32 p = QRandomGenerator::global()->generate();
		db->put(1, qx::pack((quint32)p), d);
		QByteArray d2 = db->get(1, qx::pack((quint32)p), true);
		QCOMPARE(d2, d);
	}
}

void TestQxDb::test_model()
{
	reopendb();
	for (int i=0;i < 1000;i++) {
		QByteArray d = randomData(100, 200);
		db->put(1, qx::pack((quint32)i), d);
	}
	auto* m = new qx::db::DbTableModel(db, 1, this);
	auto tester = new QAbstractItemModelTester(m);
}

void TestQxDb::test_trx()
{
	reopendb();
	db->put(1, qx::pack((quint32)12), "bbbb");
	auto trx = db->beginWrite("test");
	db->put(1, qx::pack((quint32)12), "aaaa");
	db->printStat();
	trx.abort();
	reopendb();
	QByteArray d2 = db->get(1, qx::pack((quint32)12), true);
	QCOMPARE(d2, QByteArray("bbbb"));
}

void TestQxDb::test_bulk()
{
	reopendb();

}

QTEST_APPLESS_MAIN(TestQxDb)

#include "tst_testqxdb.moc"
