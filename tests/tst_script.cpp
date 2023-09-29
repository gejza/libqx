#include <QtTest>

#include <qx/vm/runnerjs.h>

class QxTestScript : public QObject
{
    Q_OBJECT

public:
    QxTestScript() = default;
    ~QxTestScript() = default;

private slots:
    void test_base();

};

void QxTestScript::test_base()
{
    auto* r = new qx::vm::RunnerJS(this);
    r->init();
    QCOMPARE(r->exec("1+1"), "2");
    QCOMPARE(r->exec("qx.version"), QCoreApplication::applicationVersion());
    delete r;
}

QTEST_GUILESS_MAIN(QxTestScript)

#include "tst_script.moc"
