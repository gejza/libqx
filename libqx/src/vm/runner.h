#ifndef QX_VM_RUNNER_H
#define QX_VM_RUNNER_H

#include "../assert.h"
#include <QObject>

namespace qx {
namespace vm {

class LIBQX_EXPORT Runner : public QObject
{
    Q_OBJECT
    QX_CLASS_CATEGORY
    using Super = QObject;
public:
    explicit Runner(QObject *parent = nullptr);

    virtual QString exec(const QString& cmd) = 0;
    virtual QStringList complete(const QString &cmd, QString &prefix) = 0;
    virtual void registerObject(const QString& name, QObject* obj) = 0;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_RUNNER_H
