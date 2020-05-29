#ifndef QX_VM_CONTEXT_H
#define QX_VM_CONTEXT_H

#include "../libqx_global.h"
#include "objref.h"
#include "tokenizer.h"

#include <QStack>
#include <QTextStream>

class QTextStream;

namespace qx {
namespace vm {

class Tokenizer;
class BindObject;

class LIBQX_EXPORT Context
{
public:
	Context(Context* parent);
	virtual void ctx_err(const QString& errmsg);
	virtual QIODevice* cout();

	//virtual BindObject* binding();

	Context* _parent = nullptr;
};

class LIBQX_EXPORT ContextStdOut : public Context
{
	using Super = Context;
public:
	explicit ContextStdOut(Context* parent);
	QIODevice * cout() override;
};

class LIBQX_EXPORT CallContext : public Context
{
	using Super = Context;
public:
	explicit CallContext(Context* parent);
};

//class LIBQX_EXPORT ContextVm : public CallContext
//{
//	using Super = CallContext;
////public:
//	explicit ContextVm(ObjRef root, Context* parent);
//	ContextVm(AbstractRef* ref, Context* parent);
//	//bool parse(const QString& cmd);
//	bool parse(const QString& cmd);

//	QStringList complete(const QString &prefix);
//	//QString prefix;
//	void run();

//	ObjRef item(const QString& name);
//	void dump();
//protected:
//	void pushOp(char op);
//	void pushObj(const ObjRef& ref);
//	void pushName(const QString& str);

//	QStack<ObjRef> _heap;
//	QStack<char> _op;
//	ObjRef _root;
//public:
//	Tokenizer t;
//};

} // namespace vm
} // namespace qx

#endif // QX_VM_CONTEXT_H
