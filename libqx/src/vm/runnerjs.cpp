#include "runnerjs.h"
#include "scriptmodule.h"
#include "../assert.h"

#include <QCoreApplication>
#include <QJSEngine>
#include <QJSValueIterator>

namespace qx {
namespace vm {

RunnerJS::RunnerJS(QObject *parent)
    : Super{parent}
{

}

RunnerJS::~RunnerJS()
{
    if (_eng) {
        _eng->globalObject().deleteProperty("qx");
        _eng->globalObject().deleteProperty("app");
        _eng->collectGarbage();
        delete _eng;
    }
}

void RunnerJS::init()
{
    if (!_eng) {
        _eng = new QJSEngine(this);
        _eng->installExtensions(QJSEngine::TranslationExtension | QJSEngine::ConsoleExtension);
        QJSValue app = _eng->newQObject(QCoreApplication::instance());
        _eng->globalObject().setProperty("app", app);
        qInfo() << _eng->objectOwnership(QCoreApplication::instance());
        _eng->setObjectOwnership(QCoreApplication::instance(), QJSEngine::CppOwnership);
        auto sym = _eng->newSymbol("symbol");
        _eng->globalObject().setProperty("sym", sym);
        auto* m = new ScriptModule(QCoreApplication::instance());
        QJSValue mjs = _eng->newQObject(m);
        qInfo() << _eng->objectOwnership(m);
        _eng->setObjectOwnership(m, QJSEngine::CppOwnership);
        _eng->globalObject().setProperty("qx", mjs);
    }
}

QString RunnerJS::exec(const QString& cmd)
{
    if (QX_ASSERT(_eng, "Runner not initialized", this)) {
        QJSValue evaluationResult = _eng->evaluate(cmd);
        return evaluationResult.toString();
    }
    return QString();
}

QStringList RunnerJS::complete(const QString& cmd, QString& prefix)
{
    QStringList sl = cmd.isEmpty() ? QStringList() : cmd.split('.', Qt::KeepEmptyParts);
    QJSValue v = _eng->globalObject();
    for (QString& s : sl) {
        auto ml = members(v);
        if (ml.contains(s)) {
            v = v.property(s);
        } else {
            prefix = s;
            return ml.filter(s);
        }
    }
    return members(v);
}

void RunnerJS::registerObject(const QString& name, QObject* obj)
{
    if (!QX_ASSERT(!name.isEmpty(), obj)) {
        return;
    }
    if (!_eng) {
        init();
    }
    QJSValue mjs = _eng->newQObject(obj);
    qInfo() << _eng->objectOwnership(obj);
    _eng->setObjectOwnership(obj, QJSEngine::CppOwnership);
    _eng->globalObject().setProperty(name, mjs);
    qInfo() << "Registered" << name;
}

QStringList RunnerJS::members(const QJSValue& val)
{
    QStringList ret;
    QJSValueIterator it(val.prototype());
    if (!it.hasNext()) {
        qWarning() << val.toString();
    }
    while (it.hasNext()) {
        it.next();
        ret << it.name();
    }
    QJSValueIterator it2(val);
    if (!it2.hasNext()) {
        qInfo() << val.toString();
    }
    while (it2.hasNext()) {
        it2.next();
        ret << it2.name();
    }
    return ret;
}

} // namespace vm
} // namespace qx
