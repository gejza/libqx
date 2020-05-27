#ifndef QX_VM_ENV_H
#define QX_VM_ENV_H

#include "../libqx_global.h"
#include "objref.h"
#include "command.h"

class QTextStream;

namespace qx {
namespace vm {

class Context;

class LIBQX_EXPORT Env
{
public:
	Env();
	~Env();
	static Env* instance();

	void addCmd(ObjRef cmd);
	Command *addCmd(const QString& name, Command::ExecFunc fnc);

	template<typename Ret, typename... Args>
	CommandV<Ret, Args...>* addCmdV(const QString& name, typename CommandV<Ret, Args...>::ExecFunc fnc) {
		auto* nc = new CommandV<Ret, Args...>(name);
		nc->execfnc = fnc;
		addCmd(nc);
		return nc;
	}

	void registerObject(const QString& name, QObject *obj);
	void registerRef(const QString& name, const ObjRef& ref);

	void help(QTextStream& out) const;
	void runCmd(const QString& cmd, Context* ctx);

	QStringList complete2(const QString& cmd, QString& prefix);

	//ObjRef findRef(const QString& n);

	const QObjectListRef& rootRef() {return m_objs;}
private:
	QObjectListRef m_objs;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_ENV_H
