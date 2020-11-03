#ifndef QX_SCRIPT_ENV_H
#define QX_SCRIPT_ENV_H

#include "../libqx_global.h"
#include "../io/consoletrait.h"
#include <QObject>
#ifdef QT_SCRIPT_LIB
#include <QScriptEngine>
#endif

class QScriptEngineDebugger;
class QMainWindow;

namespace qx {
namespace script {

#ifdef QT_SCRIPT_LIB

class LIBQX_EXPORT Env : public QObject, public io::ConsoleTrait
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit Env(QObject *parent = nullptr);
	QScriptEngine* eng() {return m_eng;}
	QScriptEngineDebugger* setDebug();

	QScriptValue runFile(const QString& fn);
	void registerObject(const QString& name, QObject *obj);

	QStringList propertyList(const QScriptValue& val, const QString &pref);

	QStringList complete(const QString &, QString& pref) Q_DECL_OVERRIDE;
	QString exec(const QString &) Q_DECL_OVERRIDE;

	Q_INVOKABLE QScriptValue dump(const QScriptValue& val);
private:
	QScriptEngine* m_eng = nullptr;
	QScriptEngineDebugger* m_dbg = nullptr;
};

#else
using Env = io::ConsoleTraitNull;

#endif

} // namespace script
} // namespace qx


#endif // QX_SCRIPT_ENV_H
