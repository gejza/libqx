#ifndef QX_VM_RUNNERJS_H
#define QX_VM_RUNNERJS_H

#include "runner.h"

class QJSEngine;
class QJSValue;

namespace qx {
namespace vm {

class LIBQX_EXPORT RunnerJS : public Runner
{
    Q_OBJECT
    using Super = Runner;
public:
    explicit RunnerJS(QObject *parent = nullptr);
    ~RunnerJS() override;
    void init();
    QString exec(const QString& cmd) override;
    QStringList complete(const QString &cmd, QString &prefix) override;
    void registerObject(const QString& name, QObject* obj) override;

    QJSEngine* eng() {return _eng;}

    static QStringList members(const QJSValue& val);
protected:
    QJSEngine* _eng = nullptr;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_RUNNERJS_H
