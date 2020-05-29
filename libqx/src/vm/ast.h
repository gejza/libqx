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

	bool parse(const QString& cmd);
	Type next();
	QString str() const;
	QString remainStr() const;

	void dump();
	void run();
	QStringList complete(const QString &prefix);

	bool is_incomplete = false;
	struct OpCaps
	{
		int prior = 0;
		bool left = false;
	};

protected:
	void pushOp(QChar op);
	void doOp(QChar op);
	void pushObj(const ObjRef& ref);
	void pushName(const QString& str);

	ObjRef item(const QString& name);

	Context* _ctx = nullptr;
	QStack<ObjRef> _heap;
	QStack<QChar> _op;
	ObjRef _root;

	int _pos = 0;
	int _end = 0;
	Type _type;
	bool _skip_ws = true;
	QHash<QChar, OpCaps> _ops;
private:
	QString _src;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_AST_H
