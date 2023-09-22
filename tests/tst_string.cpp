#include <QtTest>

#include <qx/string/format.h>

class QxTestString : public QObject
{
    Q_OBJECT

public:
    QxTestString() = default;
    ~QxTestString() = default;

private slots:
    void test_format();
};




QTEST_APPLESS_MAIN(QxTestString)

#include "tst_string.moc"
