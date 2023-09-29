#include <QtTest>

#include <qx/tree/treemodel.h>

class QxTestTree : public QObject
{
    Q_OBJECT

public:
    QxTestTree() = default;
    ~QxTestTree() = default;

private slots:
    void test_tree();
};

class TestModel : public qx::tree::TreeModel
{
    using Super = qx::tree::TreeModel;

public:
    using Super::Super;
};

void QxTestTree::test_tree()
{
    //auto *tm = new TestModel;

    //auto tester = new QAbstractItemModelTester(tm);
}

QTEST_APPLESS_MAIN(QxTestTree)

#include "tst_tree.moc"
