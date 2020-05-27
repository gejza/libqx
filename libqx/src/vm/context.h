#ifndef QX_VM_CONTEXT_H
#define QX_VM_CONTEXT_H

#include "../libqx_global.h"
#include "objref.h"

#include <QStack>
#include <QTextStream>

class QTextStream;

namespace qx {
namespace vm {

class Tokenizer;

class LIBQX_EXPORT Context
{
public:
	Context();
	virtual void ctx_err(const QString& errmsg);
	virtual QTextStream& ctx_out() = 0;
};

class ContextVm : public Context
{
public:
	explicit ContextVm(Context* parent);
	//bool parse(const QString& cmd);
	bool parse(Tokenizer& t);

	QStringList complete(const QString &prefix);
	//QString prefix;
	void run();

	QTextStream & ctx_out() override;
protected:
	void pushOp(char op);
	void pushObj(const ObjRef& ref);
	void pushName(const QString& str);

	Context* _parent = nullptr;
	QStack<ObjRef> _heap;
	QStack<char> _op;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_CONTEXT_H
