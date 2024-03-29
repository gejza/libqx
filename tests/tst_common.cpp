#include <QtTest>

#include <qx.h>
#include <qx/config.h>
#include <qx/system/stacktrace.h>
#include <qx/utils.h>

QX_CATEGORY("test.qx.cat1")

class QxTestCommon : public QObject
{
    Q_OBJECT
    QX_CLASS_CATEGORY
public:
    QxTestCommon() = default;
    ~QxTestCommon() = default;

    enum Enum1 {
        EH1 = qx::Hash64_CT("parameter1"),
        EH2 = qx::Hash64_CT("parameter2"),
    };

    static constexpr uint64_t H1 = qx::Hash64_CT("nejaky hodne dlouhy string");
private slots:
    void test_config();
    void test_core1();
    void test_assert();
};

QX_CLASS_DEFINE_CATEGORY(QxTestCommon, "test.common")

void QxTestCommon::test_config()
{
    qInfo() << QX_VERSION;
}

void QxTestCommon::test_core1()
{
    static_assert(qx::Hash32_CT("nejaky hodne dlouhy string") != qx::Hash32_CT("string2"));
    static_assert(qx::Hash64_CT("nejaky hodne dlouhy string") != qx::Hash64_CT("string2"));

    static_assert(qx::Hash64_CT("aaabbbcccddd12345") == qx::Hash64_CT(L"aaabbbcccddd12345"));

    std::string s = "nejaky hodne dlouhy string";
    uint64_t h1 = qx::Hash64_CT(s.c_str(), s.size());
    QCOMPARE(h1, QxTestCommon::H1);

    //QBENCHMARK {
        /*qx::io::LineBlockList lb;
        lb.addString("stat").setBackgroundColor(Qt::green).setMargin(2);
        lb.addString(qx::Utils::msecsToString(120)).setMargin(2);
        for (int i=0;i < 20;++i) {
            auto lb1 = lb.addList();
            lb1.addString(QString(" %1 ").arg(10)).setMargin(2);
            lb1.addString(QString("[%1/%2]").arg(11111).arg(222222)).setMargin(2);
        }
        lb.addString(QString(" %1 ").arg(qx::Utils::msecsToString(123456))).setMargin(2);
        lb.addProgress(23, 178, 0).setMargin(1);
        //QString s = lb.toString(qx::io::LineBlock::RenderFormat::AnsiEscape, 110, qx::io::LineBlock::RenderOptions());

*/
    //}
}


void QxTestCommon::test_assert()
{
	QTest::ignoreMessage (QtWarningMsg, "Warning log");
	qxDebug () << "Debug log";
	qxInfo () << "Debug log";
	qxWarning () << "Warning log";

	const auto ctx = QX_MSG_CONTEXT ();
	QCOMPARE(ctx.category, "test.common");


}




QTEST_APPLESS_MAIN(QxTestCommon)

#include "tst_common.moc"
