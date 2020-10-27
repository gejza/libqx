#ifndef QX_VM_NSREF_H
#define QX_VM_NSREF_H

#include "command.h"

namespace qx {
namespace vm {

class LIBQX_EXPORT NamespaceRef : public AbstractRef
{
public:
	Flags flags() const override {return Flags();}
	QVariant eval(Context *ctx) override;

	MemberList members() const override;

	ObjRef member(const QString &n) const override;
	QString displayName() const override;

	void help(QTextStream& out) const;

	void addCmd(ObjRef cmd);
	Command *addCmd(const QString& name, Command::ExecFunc fnc);

	template<typename Ret, typename... Args>
	CommandV<Ret, Args...>* addCmdV(const QString& name, typename CommandV<Ret, Args...>::ExecFunc fnc) {
		auto* nc = new CommandV<Ret, Args...>(name);
		nc->execfnc = fnc;
		addCmd(nc);
		return nc;
	}

	using PropFunc = std::function<ObjRef()>;

	Q_DECL_DEPRECATED void registerObject(const QString& name, QObject *obj);
	void registerRef(const QString& name, const ObjRef& ref);
	void registerProp(const QString& name, PropFunc fnc);
protected:
	Q_DECL_DEPRECATED static NamespaceRef* global();
protected:
	QMap<QString, ObjRef> objs;
	QMap<QString, PropFunc> props;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_NSREF_H
