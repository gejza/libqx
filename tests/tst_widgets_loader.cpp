#include <QtTest>
#include "qtestcase.h"

#include <qx/utils.h>
#include <qx/stats.h>

#include <qx/ui/filepatheditorwidget.h>
#include <qx/ui/loader.h>

class QxWidgetsLoader : public QObject
{
    Q_OBJECT

public:
    QxWidgetsLoader() = default;
    ~QxWidgetsLoader() = default;

private slots:
    void test_loader();
};

void QxWidgetsLoader::test_loader()
{
    auto *l = qx::ui::Loader::instance();
    QString input = QFINDTESTDATA("resource/simpleform.ui");
    QVERIFY(!input.isEmpty());
    QWidget *w = l->loadWidget(input);
    auto *pe = w->findChild<qx::ui::FilePathEditorWidget *>();
    QCOMPARE_NE(pe, nullptr);
}

QTEST_MAIN(QxWidgetsLoader)

#include "tst_widgets_loader.moc"
