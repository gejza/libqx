#ifndef QX_VM_AST_H
#define QX_VM_AST_H

#include "scanner.h"

#include <QStack>
#include <QString>
#include <QCoreApplication>

namespace qx {
namespace vm {

class Context;

struct Stack
{
	QStack<ObjRef> heap;
	QStack<Op> op;

	void doOp(Op op);
	void pushOp(Op op);
	void push(const ObjRef& r) {heap.push(r);}
	QPair<ObjRef,ObjRef> popTwo();
	ObjRef pop() {return heap.pop();}
	bool isError() const;
	void finish();
	ObjRef get();
	void dump(QTextStream& out);
};

class LIBQX_EXPORT Ast
{
	Q_DECLARE_TR_FUNCTIONS(Ast)
public:

	explicit Ast(ObjRef root, Context* ctx);
	Ast(AbstractRef* ref, Context* ctx);

	//QString errorString() const;

	ObjRef parse(const QString& cmd, bool incomplete = false);

	QString remainStr() const;

protected:
	//QString str() const;
	//const Range& range() const {return _range;}
	ObjRef parseScript();
	ObjRef parseExpression();
	ObjRef unaryExpression();
	//Type parseExpression();

	void pushMode(Scanner::Mode m);
	void popMode();
	Scanner::Mode mode() {return !_modes.isEmpty() ? _modes.top():Scanner::Mode::Basic;}

	//void pushObj(const ObjRef& ref);
	void pushName(const QString& str);
	void pushOp(Op op);

	ObjRef item(const QString& name);

	QStack<Scanner::Mode> _modes;
	Context* _ctx = nullptr;

	ObjRef _root;
	Stack _stack;

	//Range _range;
	//Type _type;
	QList<OpCaps> _ops;
	OpCaps::OpDef ops(QChar o) const {
		OpCaps::OpDef it = _ops.begin();
		for (it=_ops.begin();it != _ops.end() && it->_c != o;++it);
		return it;
	}
private:
	//QString _src2;
	Scanner _sc;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_AST_H
