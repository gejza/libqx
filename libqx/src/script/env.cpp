#include "env.h"
#include "../utils.h"

#include <QDebug>
//#include <QAction>
#include <QJsonDocument>
#include <QScriptEngineDebugger>

namespace qx {
namespace script {

QScriptValue print_function(QScriptContext *context, QScriptEngine *engine)
{
	QString result;
	for (int i = 0; i < context->argumentCount(); ++i) {
		if (i > 0)
			result.append(" ");
		result.append(context->argument(i).toString());
	}
	qInfo() << result;
	return engine->undefinedValue();
}

Env::Env(QObject *parent)
	: Super(parent)
{
	m_eng = new QScriptEngine(this);
	m_eng->globalObject().setProperty("env", m_eng->newQObject(this));
	m_eng->globalObject().setProperty("print", m_eng->newFunction(print_function));
}

QScriptEngineDebugger* Env::setDebug()
{
#ifndef QT_NO_SCRIPTTOOLS
	if (!m_dbg) {
		m_dbg = new QScriptEngineDebugger(this);
	}
	m_dbg->attachTo(m_eng);
	return m_dbg;
#endif
	return nullptr;
}

QScriptValue Env::runFile(const QString &fn)
{
	QScriptValue jv = m_eng->evaluate(Utils::fileContent(fn), fn);
	if (jv.isError()) {
		qWarning() << fn << ":" << jv.toString();
	}
	return jv;
}

QScriptValue Env::dump(const QScriptValue &val)
{
	return QString::fromUtf8(QJsonDocument::fromVariant(val.toVariant()).toJson());
}

} // namespace script
} // namespace qx
