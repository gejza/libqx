#ifndef QX_VM_AST_H
#define QX_VM_AST_H

#include "objref.h"

#include <QStack>
#include <QString>
#include <QCoreApplication>

namespace qx {
namespace vm {

class Context;

struct OpCaps
{
	enum class Asoc {
		Left,
		Right,
		Begin,
		End,
		None,
	};
	OpCaps(QChar c, Asoc a, int p = 0) {
		_c = c;
		_asoc = a;
		_prec = p;
	}
	QChar _c;
	Asoc _asoc = Asoc::None;
	int _prec = 0;

	bool isLess(const OpCaps& o) const {
		if (o._asoc == Asoc::Begin) {
			return false;
		}
		if (_asoc == Asoc::Left) {
			return _prec <= o._prec;
		}
		if (_asoc == Asoc::Right) {
			return _prec < o._prec;
		}
		return true;
	}
	using OpDef = QList<OpCaps>::const_iterator;
};

struct Op
{
	OpCaps::OpDef _c;
	Range range;
	//TODO prejmenovat
	bool isLess(const Op& o) const {
		return _c->isLess(*o._c);
	}
	bool operator==(QChar c) const {
		return _c->_c == c;
	}
	bool operator!=(QChar c) const {
		return _c->_c != c;
	}
	QString str() const {
		return QString("%1[%2,%3]").arg(_c->_c).arg(range.beg).arg(range.end);
	}
};

struct Stack
{
	QStack<ObjRef> heap;
	QStack<Op> op;

	void doOp(Op op);
	void pushOp(Op op);
	QPair<ObjRef,ObjRef> popTwo();
	bool isError() const;
	void finish();
	ObjRef get();
	void dump(QTextStream& out);
};

class LIBQX_EXPORT Ast
{
	Q_DECLARE_TR_FUNCTIONS(Ast)
public:
	enum class Mode {
		Basic,
		JavaScript,
		String,
	};
	enum class Type {
		End,
		Unfinished,
		WhiteSpace,
		Name,
		String,
		Number,
		Operator,
		Comma,
		BeginParences,
		EndParences,
		ScriptBegin,
		ScriptEnd,
		BasicBegin,
		BasicEnd,
		Unknown,
	};

	explicit Ast(ObjRef root, Context* ctx);
	Ast(AbstractRef* ref, Context* ctx);

	//QString errorString() const;

	ObjRef parse(const QString& cmd, bool incomplete = false);

	bool isNext(const char* str, int p) const;

	Type shift();
	QString str() const;
	const Range& range() const {return _range;}
	QString remainStr() const;

protected:
	ObjRef parseScript();
	ObjRef parseExpression();
	ObjRef unaryExpression();
	//Type parseExpression();

	void pushMode(Mode m);
	void popMode();
	Mode mode() {return !_modes.isEmpty() ? _modes.top():Mode::Basic;}

	//void pushObj(const ObjRef& ref);
	void pushName(const QString& str);
	void pushOp(Op op);

	ObjRef item(const QString& name);

	QStack<Mode> _modes;
	Context* _ctx = nullptr;

	ObjRef _root;
	Stack _stack;

	Range _range;
	Type _type;
	bool _skip_ws = true;
	QList<OpCaps> _ops;
	OpCaps::OpDef ops(QChar o) const {
		OpCaps::OpDef it = _ops.begin();
		for (it=_ops.begin();it != _ops.end() && it->_c != o;++it);
		return it;
	}
private:
	QString _src;
	bool is_incomplete = false;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_AST_H
