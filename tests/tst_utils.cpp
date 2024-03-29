#include <QtTest>

#include <qx/stats.h>
#include <qx/system/stacktrace.h>
#include <qx/utils.h>

class QxTestUtils : public QObject
{
    Q_OBJECT

public:
    QxTestUtils() = default;
    ~QxTestUtils() = default;

    enum Enum1 {
        EH1 = qx::Hash64_CT("parameter1"),
        EH2 = qx::Hash64_CT("parameter2"),
    };

    static constexpr uint64_t H1 = qx::Hash64_CT("nejaky hodne dlouhy string");
private slots:
    void test_core1();
    void test_durationStats();
    void test_backtrace();
    void test_decodesymbol();
};

void QxTestUtils::test_core1()
{
    static_assert(qx::Hash32_CT("nejaky hodne dlouhy string") != qx::Hash32_CT("string2"));
    static_assert(qx::Hash64_CT("nejaky hodne dlouhy string") != qx::Hash64_CT("string2"));

    static_assert(qx::Hash64_CT("aaabbbcccddd12345") == qx::Hash64_CT(L"aaabbbcccddd12345"));

    std::string s = "nejaky hodne dlouhy string";
    uint64_t h1 = qx::Hash64_CT(s.c_str(), s.size());
    QCOMPARE(h1, QxTestUtils::H1);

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

void testMeterFunction(auto &cnt, auto mstime)
{
    qx::ExecDurationTimer dt(&cnt);
    dt.start();
    QTest::qWait(std::chrono::duration_cast<std::chrono::milliseconds>(mstime).count());
    dt.stop();
}

using namespace std::chrono_literals;

void QxTestUtils::test_durationStats()
{
    qx::ExecDurationCounter cnt(100ms, __PRETTY_FUNCTION__);
    for (int i=0;i < 100;++i) {
        testMeterFunction(cnt, 20ms);
        testMeterFunction(cnt, 50ms);
        testMeterFunction(cnt, 20ms);
    }
}

void QxTestUtils::test_backtrace()
{
    const auto bt = qx::system::BackTrace::pick();
    for (const auto &s : bt) {
        qInfo() << s;
    }
    /*for (int i=0;i < bt.size();++i) {
        qInfo() << bt.addrAt(i);
    }*/
}

void QxTestUtils::test_decodesymbol()
{
    QCOMPARE(qx::system::BackTrace::decodeSymbol(
                 QLatin1StringView("/lib/libc.so.6(__libc_start_main+0xf3) [0x4a937413]"),
                 qx::system::BackTrace::Demangle)
                 .function(),
             "__libc_start_main");
    QCOMPARE(qx::system::BackTrace::decodeSymbol(
                 QLatin1StringView("0   qxtest_utils                        0x00000001028e8b0c "
                                   "_ZN11QxTestUtils14test_backtraceEv + 28"),
                 qx::system::BackTrace::Demangle)
                 .function(),
             "QxTestUtils::test_backtrace()");
}

QTEST_APPLESS_MAIN(QxTestUtils)

#include "tst_utils.moc"
