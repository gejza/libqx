#ifndef QX_VM_AST_H
#define QX_VM_AST_H

#include "objref.h"

#include <QStack>
#include <QString>

namespace qx {
namespace vm {

class Context;

class LIBQX_EXPORT Ast
{
public:
	enum class Type {
		End,
		WhiteSpace,
		Name,
		String,
		Number,
		Operator,
		Unknown,
	};

	explicit Ast(ObjRef root, Context* ctx);
	Ast(AbstractRef* ref, Context* ctx);

	bool isError() const;
	QString errorString() const;

	bool parse(const QString& cmd);
	Type next();
	QString str() const;
	QString remainStr() const;

	void dump();
	void run();
	void finish();
	QStringList complete(const QString &prefix);

	ObjRef value();

	void dumpDot(QTextStream& out);

	bool is_incomplete = false;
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
			_prior = p;
		}
		QChar _c;
		Asoc _asoc = Asoc::None;
		int _prior = 0;

		bool nomore(const OpCaps& o) const {
			if (o._asoc == Asoc::Begin) {
				return false;
			}
			if (_asoc == Asoc::Left) {
				return _prior <= o._prior;
			}
			if (_asoc == Asoc::Right) {
				return _prior < o._prior;
			}
			return true;
		}
	};
	using OpDef = QList<OpCaps>::const_iterator;
	struct Op
	{
		OpDef _c;
		int beg = 0;
		int end = 0;
		bool nomore(const Op& o) const {
			return _c->nomore(*o._c);
		}
		bool operator==(QChar c) const {
			return _c->_c == c;
		}
		bool operator!=(QChar c) const {
			return _c->_c != c;
		}
		QString str() const {
			return QString("%1[%2,%3]").arg(_c->_c).arg(beg).arg(end);
		}
	};

protected:
	void pushOp(Op op);
	void doOp(Op op);
	void pushObj(const ObjRef& ref);
	void pushName(const QString& str);
	QPair<ObjRef,ObjRef> popTwo();

	ObjRef item(const QString& name);

	Context* _ctx = nullptr;
	QStack<ObjRef> _heap;
	QStack<Op> _op;
	ObjRef _root;

	int _pos = 0;
	int _end = 0;
	Type _type;
	bool _skip_ws = true;
	QList<OpCaps> _ops;
	OpDef ops(QChar o) const {
		OpDef it = _ops.begin();
		for (it=_ops.begin();it != _ops.end() && it->_c != o;++it);
		return it;
	}
private:
	QString _src;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_AST_H
