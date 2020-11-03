#include "env.h"
#include "../utils.h"

#include <QDebug>
//#include <QAction>
#include <QJsonDocument>
#include <QScriptEngineDebugger>
#include <QScriptValueIterator>
#include <QLoggingCategory>

namespace qx {
namespace script {

Q_DECLARE_LOGGING_CATEGORY(logJs)
Q_LOGGING_CATEGORY(logJs, "qx.vm.js", QtInfoMsg)

#define jsInfo() qCInfo(logJs)
#define jsWarning() qCWarning(logJs)
#define jsCritical() qCCritical(logJs)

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
	m_eng->setProcessEventsInterval(200);
	registerObject("env", this);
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
	jsInfo() << "Run script" << fn;
	QScriptValue jv = m_eng->evaluate(Utils::fileContent(fn), fn);
	if (eng()->hasUncaughtException()) {
		qWarning() << "Script error on line" << eng()->uncaughtExceptionLineNumber() << eng()->uncaughtException().toString() << eng()->uncaughtExceptionBacktrace();
	}
	if (jv.isError()) {
		qWarning() << fn << ":" << jv.toString();
	}
	return jv;
}

void Env::registerObject(const QString &name, QObject *obj)
{
	jsInfo() << "Registering object" << name << obj;
	m_eng->globalObject().setProperty(name, m_eng->newQObject(obj));
}

QStringList Env::propertyList(const QScriptValue &val, const QString& pref)
{
	QStringList ret;
	QScriptValueIterator it(val);
	while (it.hasNext()) {
		it.next();
		if (it.flags() & QScriptValue::SkipInEnumeration) {
			continue;
		}
		if (it.name().startsWith(pref)) {
			ret << it.scriptName();
		}
	}
	if (val.prototype().isObject()) {
		ret << propertyList(val.prototype(), pref);
	}
	return ret;
}

QStringList Env::complete(const QString &cmd, QString &pref)
{
	int n = cmd.size()-1;
	while (n > 0) {
		if (cmd.at(n-1) != '.' && !cmd.at(n-1).isLetterOrNumber()) {
			break;
		}
		n--;
	}
	QStringList pp = cmd.mid(n).split('.');
	if (pp.size() < 1) {
		return propertyList(m_eng->globalObject(), pref);
	}
	pref = pp.last();
	pp.removeLast();
	QScriptValue cv = m_eng->globalObject();
	for (QString n : pp) {
		cv = cv.property(n);
	}
	return propertyList(cv, pref);
}

QString Env::exec(const QString & cmd)
{
	QScriptValue ret = eng()->evaluate(cmd, "typein");
	if (eng()->hasUncaughtException()) {
		qWarning() << "Script error on line" << eng()->uncaughtExceptionLineNumber() << eng()->uncaughtException().toString() << eng()->uncaughtExceptionBacktrace();
		return eng()->uncaughtException().toString();
	}

	if (!ret.isUndefined()) {
		return ret.toString();
	}
	return QString();
}

QScriptValue Env::dump(const QScriptValue &val)
{
	return QString::fromUtf8(QJsonDocument::fromVariant(val.toVariant()).toJson());
}

} // namespace script
} // namespace qx
