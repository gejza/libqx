#include "loader.h"
#include "../ui/collapsiblewidget.h"
#include "../ui/filepatheditorwidget.h"
#include "../widget/squeezelabel.h"
#include "qobject.h"
#include <qx/assert.h>

#include <QDir>
#include <QGuiApplication>

namespace qx {
namespace ui {

QX_CLASS_DEFINE_CATEGORY(Loader, "qx.ui.loader")

Loader *Loader::instance()
{
    static Loader *loader = nullptr;
    if (!loader) {
        loader = new Loader(qApp);
        qInfo() << loader->availableWidgets() << loader->pluginPaths()
                << loader->workingDirectory();

        loader->registerWidget(&ui::FilePathEditorWidget::staticMetaObject);
        loader->registerWidget(&ui::CollapsibleWidget::staticMetaObject);
    }
    return loader;
}

void Loader::registerWidget(const QMetaObject *mo)
{
    //QX_ASSERT(!_metas.contains(mo));
    qxInfo() << "Registering" << mo;
    _metas.emplaceBack(mo);
}

void Loader::registerCreator(const QString &name, CreateFunction &&fnc)
{
    _metas.emplaceBack(name, std::move(fnc));
}

QWidget *Loader::createWidget(const QString &className, QWidget *parent, const QString &name)
{
    qxInfo() << "Creating widget" << className << name;
    if (className == "QLabel") {
        auto *p = new widget::SqueezeLabel(parent);
        p->setObjectName(name);
        p->setStyleSheet("QLabel { background-color : red; color : blue; }");
        return p;
    }
    if (const auto *m = findMetaForClass(className)) {
        qxInfo() << "Custom widget" << className << name;
        QWidget *w = m->createWidget(parent, name);
        QX_ASSERT(w);
        w->setObjectName(name);
        QX_ASSERT(w->isWidgetType());
        return qobject_cast<QWidget *>(w);
    }

    qxInfo() << "Creating widget" << className << name;
    return Super::createWidget(className, parent, name);
}

QAction *Loader::createAction(QObject *parent, const QString &name)
{
    qxInfo() << "Creating action" << name;
    return Super::createAction(parent, name);
}

const Loader::WidgetType *Loader::findMetaForClass(const QString &className) const
{
    for (const auto &m : _metas) {
        if (m.name() == className) {
            return &m;
        }
    }
    return nullptr;
}

QWidget *Loader::loadWidget(const QString &name, QWidget *parentWidget)
{
    qxInfo() << "Loading" << name;
    QFile file(name);
    file.open(QFile::ReadOnly);
    QWidget *w = Loader::instance()->load(&file, parentWidget);
    QX_ASSERT(w, name, Loader::instance()->errorString());
    file.close();
    return w;
}

Loader::WidgetType::WidgetType(const QString &_n, CreateFunction &&f)
    : n(_n)
    , _create(std::move(f))
{}

Loader::WidgetType::WidgetType(const QMetaObject *_mo)
    : mo(_mo)
{}

QString Loader::WidgetType::name() const
{
    if (!n.isEmpty()) {
        return n;
    }
    if (mo) {
        return mo->className();
    }
    return "";
}

QWidget *Loader::WidgetType::createWidget(QWidget *parent, const QString &n) const
{
    if (_create) {
        qxInfo() << "Creating widget" << name() << "by creator";
        QWidget *w = _create(parent);
        w->setObjectName(n);
        return w;
    }
    if (mo) {
        for (int i = 0; i < mo->constructorCount(); ++i) {
            qxInfo() << "Custom widget" << name() << "by metaobject constructor"
                     << mo->constructor(i).methodSignature();
            auto *p = mo->newInstance(parent);
            p->setObjectName(n);
            return qobject_cast<QWidget *>(p);
        }
    }
    qxWarning() << "Failed create widget" << name();
    return nullptr;
}

} // namespace ui
} // namespace qx
