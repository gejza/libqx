#ifndef QX_UI_LOADER_H
#define QX_UI_LOADER_H

#include <QUiLoader>
#include "../libqxwidgets_global.h"
#include <qx/assert.h>

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT Loader : public QUiLoader
{
    Q_OBJECT
    QX_CLASS_CATEGORY
    using Super = QUiLoader;

public:
    using CreateFunction = std::function<QWidget *(QWidget *)>;
    struct WidgetType
    {
        QString n;
        const QMetaObject *mo = nullptr;
        CreateFunction _create;

        WidgetType(const QString &_n, CreateFunction &&f);
        WidgetType(const QMetaObject *_mo);
        QString name() const;

        QWidget *createWidget(QWidget *parent, const QString &n) const;
    };

    using Super::Super;
    static Loader *instance();

    void registerWidget(const QMetaObject *mo);
    void registerCreator(const QString &name, CreateFunction &&fnc);

    QWidget *createWidget(const QString &className, QWidget *parent, const QString &name) override;
    QAction *createAction(QObject *parent, const QString &name) override;

    const WidgetType *findMetaForClass(const QString &className) const;

    static QWidget *loadWidget(const QString &name, QWidget *parentWidget = nullptr);

    QList<WidgetType> _metas;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_LOADER_H
