#include <QtTest>

#include <qx/string.h>

class QxTestString : public QObject
{
    Q_OBJECT

public:
    enum class Enum {
        E1,
    };
    Q_ENUM(Enum)
    QxTestString() = default;
    ~QxTestString() = default;

private slots:
    void test_format();
};

template<typename ... Args>
void test_print(Args&&... args) {
    qInfo() << (qx::string::printable(args), ...);
}

void QxTestString::test_format()
{
    QCOMPARE(qx::string::percentToString(330, 1000), "33%");
    qInfo() << qx::string::fileSizeToString(1024);
    QString t1 = qx::string::nsecsToString(1345000000);
    QString t2 = qx::string::msecsToString(1345);
    QCOMPARE(t1, t2);
    qInfo() << qx::string::avgToString(100, 100, qx::string::TimeUnit::MiliSeconds);
    qInfo() << qx::string::percentToString(200, 1000);

    test_print("str", 23, QxTestString::Enum::E1, this);
}

QTEST_APPLESS_MAIN(QxTestString)

#include "tst_string.moc"
