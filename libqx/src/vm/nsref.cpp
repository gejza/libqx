#include "nsref.h"

namespace qx {
namespace vm {

QVariant NamespaceRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	return QVariant();
}

AbstractRef::MemberList NamespaceRef::members() const
{
	MemberList ret;
	for (auto it=objs.begin();it != objs.end();++it) {
		ret << Member{Member::Type::Child, it.key()};
	}
	return ret;
}

ObjRef NamespaceRef::member(const QString &n) const
{
	auto it = objs.find(n);
	if (it != objs.end()) {
		return it.value();
	}
	return ErrorRef::create(QString("Ref error: %1 not found").arg(n));
}

QString NamespaceRef::displayName() const
{
	return QString("<global>");
}

void NamespaceRef::help(QTextStream &out) const
{
	//	for (auto it=m_cmds.begin();it != m_cmds.end();++it) {
	//		if (it->flags & Cmd::HiddenFromHelp) {
	//			continue;
	//		}
	//		out << it->name << it->description << '\n';
	//	}
	if (!objs.isEmpty()) {
		out << "Objects:" << '\n';
	}
	for (auto it=objs.begin();it != objs.end();++it) {
		out << it.key() << " = " << it.value()->displayName() << '\n';
	}
}

void NamespaceRef::addCmd(ObjRef cmd)
{
	objs.insert(cmd->displayName(), cmd);
}

Command *NamespaceRef::addCmd(const QString &name, Command::ExecFunc fnc)
{
	auto* nc = new Command(name);
	nc->execfnc = fnc;
	addCmd(nc);
	return nc;
}

void NamespaceRef::registerObject(const QString &name, QObject *obj)
{
	vmInfo() << "Registering object" << name << obj;
	objs.insert(name, QObjectRef::create(obj));
}

void NamespaceRef::registerRef(const QString &name, const ObjRef &ref)
{
	vmInfo() << "Registering ref" << name << ref;
	objs.insert(name, ref);
}

NamespaceRef *NamespaceRef::global()
{
	static ObjRefT<NamespaceRef> __ns;
	return __ns.data();
}

} // namespace vm
} // namespace qx
