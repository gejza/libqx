#include "scriptengine.h"
#include "scriptmodule.h"
#include "log.h"

#include <QCoreApplication>
#include <QFile>
#include <QJSEngine>
#include <QJSValueIterator>

namespace qx {

ScriptEngine::ScriptEngine(QObject *parent)
	: Super(parent)
{
	m_engine = new QJSEngine(this);
	m_module = new ScriptModule(this);
	registerObject(QStringLiteral("core"), m_module);
	registerObject(QStringLiteral("app"), QCoreApplication::instance());
	registerObject(QStringLiteral("eng"), this);
}

QJSValue ScriptEngine::evaluate(const QString &program,
								 const QString &fileName, int lineNumber)
{
	QJSValue globalObject = m_engine->globalObject();
	if (!fileName.isEmpty())
		globalObject.setProperty(QStringLiteral("__filename"), fileName);

	QJSValue result = m_engine->evaluate(program, fileName, lineNumber);
	checkError(result, program);

	globalObject.deleteProperty(QStringLiteral("__filename"));
	return result;
}

QJSValue ScriptEngine::evaluateFile(const QString &fileName)
{
	QFile file(fileName);
	if (!file.open(QFile::ReadOnly | QFile::Text)) {
		//Tiled::ERROR(tr("Error opening file: %1").arg(fileName));
		jsWarning() << "Error opening file:" << fileName;
		return QJSValue();
	}

	const QByteArray bytes = file.readAll();
	jsInfo() << "Evaluating" << fileName;
	return evaluate(QString::fromUtf8(bytes), fileName);
}

void ScriptEngine::registerObject(const QString &name, QObject *obj)
{
	QJSValue globalObject = m_engine->globalObject();
	globalObject.setProperty(name, m_engine->newQObject(obj));
}

bool ScriptEngine::checkError(QJSValue value, const QString &program)
{
	if (!value.isError())
		return false;

	QString errorString = value.toString();
	QString stack = value.property(QStringLiteral("stack")).toString();

	const auto stackEntries = stack.splitRef(QLatin1Char('\n'));
	if (stackEntries.size() > 0 && !stackEntries.first().startsWith(QLatin1String("%entry@"))) {
		// Add stack if there were more than one entries
		errorString.append(QLatin1Char('\n'));
		errorString.append(tr("Stack traceback:"));
		errorString.append(QLatin1Char('\n'));

		for (const auto &entry : stackEntries) {
			errorString.append(QLatin1String("  "));
			errorString.append(entry);
			errorString.append(QLatin1Char('\n'));
		}

		errorString.chop(1);
	} else if (program.isEmpty() || program.contains(QLatin1Char('\n'))) {
		// Add line number when script spanned multiple lines
		errorString = tr("At line %1: %2")
				.arg(value.property(QStringLiteral("lineNumber")).toInt())
				.arg(errorString);
	}

	m_module->error(errorString);
	return true;
}

void ScriptEngine::throwError(const QString &message)
{
#if QT_VERSION < QT_VERSION_CHECK(5, 12, 0)
	module()->error(message);
#else
	engine()->throwError(message);
#endif
}

} // namespace qx
