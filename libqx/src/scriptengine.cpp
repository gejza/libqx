#include "scriptengine.h"
#include "scriptmodule.h"
#include "log.h"
#include "pluginmanager.h"
#include "console.h"
#include "vm.h"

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

ScriptEngine::ScriptEngine(QObject *parent)
	: Super(parent)
{
	m_objs.ref.ref();
	Q_ASSERT(self == nullptr);
	self = this;
	m_engine = new QJSEngine(this);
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
		new ScriptEngine(QCoreApplication::instance());
	}
	return self;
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

void ScriptEngine::addCmd(ObjRef cmd)
{
	m_objs.objs.insert(cmd->displayName(), cmd);
}

Cmd2* ScriptEngine::addCmd(const QString &name, Cmd2::ExecFunc fnc)
{
	auto* nc = new Cmd2();
	nc->name = name;
	nc->execfnc = fnc;
	addCmd(nc);
	return nc;
}

void ScriptEngine::registerObject(const QString &name, QObject *obj)
{
	jsInfo() << "Registering object" << name << obj;
	QJSValue globalObject = m_engine->globalObject();
	globalObject.setProperty(name, m_engine->newQObject(obj));
	m_objs.objs.insert(name, ObjRef::fromObject(obj));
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
//	for (auto it=m_cmds.begin();it != m_cmds.end();++it) {
//		if (it->flags & Cmd::HiddenFromHelp) {
//			continue;
//		}
//		out << it->name << it->description << '\n';
//	}
	if (!m_objs.objs.isEmpty()) {
		out << "Objects:" << '\n';
	}
	for (auto it=m_objs.objs.begin();it != m_objs.objs.end();++it) {
		out << it.key() << " = " << it.value()->displayName() << '\n';
	}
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

void ScriptEngine::runCmd(const QString &cmd)
{
	/*
	Runner r;
	r.run(cmd);
	if (r.num.size() == 1) {
		Console::out() << r.num.pop() << '\n';
	}
	else {
		Console::out() << r.num.toList().join(',') << '\n';
	}
	return;
	*/
	QStringList args = cmd.split(' ', QString::SkipEmptyParts);
//	int f = findCommand(args.value(0));
//	if (f >= 0) {
//		Q_ASSERT(m_cmds.at(f).exec);
//		m_cmds.at(f).exec(args.mid(1));
//		return;
//	}
	ObjRef ref = m_objs.findChild(args.value(0).split('.'));
	if (!ref.isError()) {
		Console::out() << ref->exec(args.mid(1)).toString() << '\n';
		return;
	}
	else {
		Console::err() << ref->displayName() << '\n';
	}
//	auto* qo = findObject(cmd.split('.'), nullptr);
//	if (qo) {
//		out() << dump_var(QVariant::fromValue(qo)) << '\n';
//		return;
//	}
	QJSValue ret = ScriptEngine::instance()->evaluate(cmd);
	Console::out() << "ret:" << ret.toString() << '\n';
}

QStringList ScriptEngine::complete(const QString &cmd, QString &prefix)
{
	/*prefix = cmd;
	QStringList ret;
	for (QString c : Log::catNames()) {
		if (prefix.isEmpty() || c.startsWith(prefix)) {
			ret << c;
		}
	}
	return ret;
	*/

	/*QStringList paths = cmd.split(QDir::separator(), Qt::KeepEmptyParts);
	if (cmd.startsWith(QDir::separator())) {
		paths[0] = QDir::root().absolutePath();
	}
	if (paths.isEmpty()) {
		return QStringList();
	}
	QDir d = QDir::current();
	while (paths.size() > 1) {
		if (!d.cd(paths.value(0))) {
			return QStringList();
		}
		paths.removeFirst();
	}
	prefix = paths.value(0);
	return d.entryList(QStringList{QString("%1*").arg(prefix)}, QDir::AllEntries|QDir::NoDotAndDotDot);
	*/
	QStringList sl = cmd.split('.', QString::KeepEmptyParts);
	prefix = sl.value(sl.size()-1);
	sl.removeLast();
	ObjRef r = m_objs.findChild(sl);
	if (!r.isError()) {
		return r->ls(prefix);
	}
	return ObjRef::fromJsValue(m_engine->globalObject())->findChild(sl)->ls(prefix);
}

} // namespace qx
