#include "env.h"
#include "ast.h"
#include "context.h"

#include <QLoggingCategory>
#include <QStack>

namespace qx {
namespace vm {

Env::Env()
{
	m_objs.ref.ref();
//	Q_ASSERT(self == nullptr);
	//	self = this;
}

Env::~Env()
{
//	Q_ASSERT(self == this);
	//	self = nullptr;
}

Env *Env::instance()
{
	static Env __env;
	return &__env;
}

void Env::addCmd(ObjRef cmd)
{
	m_objs.objs.insert(cmd->displayName(), cmd);
}

Command *Env::addCmd(const QString &name, Command::ExecFunc fnc)
{
	auto* nc = new Command(name);
	nc->execfnc = fnc;
	addCmd(nc);
	return nc;
}

void Env::registerObject(const QString &name, QObject *obj)
{
	vmInfo() << "Registering object" << name << obj;
	m_objs.objs.insert(name, QObjectRef::create(obj));
}

void Env::registerRef(const QString &name, const ObjRef &ref)
{
	vmInfo() << "Registering ref" << name << ref;
	m_objs.objs.insert(name, ref);
}

void Env::help(QTextStream &out) const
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
}

void Env::runCmd(const QString &cmd, Context *ctx)
{
	Ast sp(ObjRef(&m_objs), ctx);
	ObjRef ref = sp.parse(cmd);
	if (ref.isError()) {
		ctx->ctx_err(ref.value<vm::ErrorRef>()->error);
		return;
	}
	ref->eval(ctx);
}

#if 0
QStringList Env::complete2(const QString &cmd, QString &prefix)
{
	Tokenizer t(cmd);
	QStack<ObjRef> heap;
	QStack<char> op;
	//heap.push(ObjRef(&m_objs));
	while (t.next()) {
		if (t.type() == Tokenizer::Type::Dot) {
			op.push('.');
		}
		else if (t.type() == Tokenizer::Type::Name) {
			if (!op.isEmpty() && op.top() == '.') {
				op.pop();
				ObjRef oo = heap.pop()->child(t.str());
				vmDebug() << "Switch" << oo;
				heap.push(oo);
			}
			else {
				ObjRef oo = m_objs.child(t.str());
				vmDebug() << "Push" << oo;
				heap.push(oo);
			}
			if (heap.top().isError()) {
				return QStringList();
			}
		}
	}
	prefix = t.remainStr();
	if (heap.isEmpty()) {
		return m_objs.ls(prefix);
	}
	else {
		return heap.top()->ls(prefix);
	}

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
	QStringList sl = cmd.split('.', Qt::KeepEmptyParts);
	prefix = sl.value(sl.size()-1);
	sl.removeLast();
	ObjRef r = m_objs.findChild(sl);
	if (!r.isError()) {
		return r->ls(prefix);
	}
	return QStringList();
}
#endif

} // namespace vm
} // namespace qx
