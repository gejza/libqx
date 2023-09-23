#include "scriptengine.h"
#include "scriptmodule.h"
#include "log.h"
#include "pluginmanager.h"
#include "vm.h"
#include "vm/jsref.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJSEngine>
#include <QJSValueIterator>
#include <QJsonValue>
#include <QStack>

#include <cmath>

namespace qx {

ScriptEngine* ScriptEngine::self = nullptr;

ScriptEngine::ScriptEngine(QJSEngine* engine, QObject *parent)
    : Super(parent), m_engine(engine)
{
	Q_ASSERT(self == nullptr);
	self = this;
	m_module = new ScriptModule(this);
	registerObject(QStringLiteral("core"), m_module);
	registerObject(QStringLiteral("app"), QCoreApplication::instance());
	registerObject(QStringLiteral("eng"), this);
	registerPlugins();
}

ScriptEngine::~ScriptEngine()
{
	Q_ASSERT(self == this);
	self = nullptr;
}

ScriptEngine *ScriptEngine::instance()
{
	if (!self) {
        qWarning() << "JS Engine not created, create default QJSEngine";
        new ScriptEngine(new QJSEngine(qApp), qApp);
    }
    return self;
}

void ScriptEngine::initEngine(QJSEngine* engine, QObject* parent)
{
    if (self) {
        //TODO assert
        qCritical() << "Script Engine already created";
    }
    new ScriptEngine(engine, parent);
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
	jsInfo() << "Registering object" << name << obj;
	QJSValue globalObject = m_engine->globalObject();
	globalObject.setProperty(name, m_engine->newQObject(obj));
}

bool ScriptEngine::checkError(QJSValue value, const QString &program)
{
	if (!value.isError())
		return false;

	QString errorString = value.toString();
	QString stack = value.property(QStringLiteral("stack")).toString();

    const auto stackEntries = stack.split(QLatin1Char('\n'));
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

	jsWarning() << errorString;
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

void ScriptEngine::registerPlugins()
{
	for (auto it=PluginManager::begin();it != PluginManager::end();++it) {
		if (!it->object->objectName().isEmpty()) {
			registerObject(it->object->objectName(), it->object);
		}
	}
}

void ScriptEngine::help(QTextStream &out) const
{

	out << "Javascript:" << "\n";
	QJSValue v = ScriptEngine::instance()->engine()->globalObject();
	QJSValueIterator it(v);
	while (it.hasNext()) {
		it.next();
		if (it.name() == "chapters") {
			continue;
		}
		//str.append("<div style='color:lightblue'>");
		QString str;
		str.append(it.name());
		str.append(" = ");
		str.append(it.value().toString());
		//str.append("</div>\n");
		out << str << '\n';
	}
}

QString ScriptEngine::runCmd(const QString &cmd)
{
	QJSValue ret = ScriptEngine::instance()->evaluate(cmd);
    //qDebug() << "ret:" << ret.toString() << '\n';
    return ret.toString();
}

QStringList ScriptEngine::complete(const QString &cmd, QString &prefix)
{
    QStringList sl = cmd.isEmpty() ? QStringList() : cmd.split('.', Qt::KeepEmptyParts);
	return vm::QJSRef::create(m_engine->globalObject())->findMember(sl)->lsm(prefix);
}

JSContext::JSContext(QJSEngine *eng, vm::Context *parent)
	: Super(parent), _eng(eng)
{

}

bool JSContext::parse(const QString &cmd)
{
	_cmd = cmd;
	return true;
}

void JSContext::run()
{
	QTextStream o(cout());
	o << _eng->evaluate(_cmd).toString() << '\n';

}

} // namespace qx
