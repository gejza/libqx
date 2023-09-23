#include "context.h"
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
	for (auto it=props.begin();it != props.end();++it) {
		ret << Member{Member::Type::Property, it.key()};
	}
	for (auto it=objs.begin();it != objs.end();++it) {
		ret << Member{Member::Type::Child, it.key()};
	}
	return ret;
}

class HelpNsRef : public CallRef
{
public:
	QVariant eval(Context *ctx) override {
		QTextStream o(ctx->cout());
		_ns->help(o);
		return QVariant();
	}
	QString displayName() const override {return QStringLiteral("help");}
	const NamespaceRef* _ns = nullptr;
protected:
};

ObjRef NamespaceRef::member(const QString &n) const
{
	if (n == "help") {
		auto* hlp_ns = new HelpNsRef;
		hlp_ns->_ns = this;
		return hlp_ns;
	}

	auto it = objs.find(n);
	if (it != objs.end()) {
		return it.value();
	}

	auto it2 = props.find(n);
	if (it2 != props.end()) {
		return it2.value()();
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
	if (!props.isEmpty()) {
		out << "Props:" << '\n';
	}
	for (auto it=props.begin();it != props.end();++it) {
		out << it.key() << '\n';
	}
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

void NamespaceRef::registerProp(const QString &name, NamespaceRef::PropFunc fnc)
{
	vmInfo() << "Registering prop" << name;
	props.insert(name, fnc);
}

NamespaceRef *NamespaceRef::global()
{
	static ObjRefT<NamespaceRef> __ns(new NamespaceRef);
	return __ns.data();
}

} // namespace vm
} // namespace qx
