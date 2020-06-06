#ifndef QX_VM_ENV_H
#define QX_VM_ENV_H

#include "../libqx_global.h"
#include "objref.h"
#include "command.h"
#include "nsref.h"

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



	//QStringList complete2(const QString& cmd, QString& prefix);

	//ObjRef findRef(const QString& n);

	//ObjRef rootRef() {return ObjRef(&m_objs);}
private:
	void runCmd(const QString& cmd, Context* ctx);
	NamespaceRef m_objs;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_ENV_H
