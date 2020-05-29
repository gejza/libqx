#include "ast.h"
#include "context.h"
#include "../iostream.h"

#include <QLoggingCategory>

namespace qx {
namespace vm {

QTextStream& operator<<(QTextStream& out, const QVariant& v)
{
	if (v.userType() == QVariant::StringList) {
		out << '[' << v.toStringList().join(',') << ']';
	}
	else if (v.canConvert(QMetaType::QString)) {
		out << v.toString();
	}
	else {
		out << v.typeName();
	}
	return out;
}

Ast::Ast(ObjRef root, Context *ctx)
	: _ctx(ctx), _root(root)
{
	_pos = 0;
	_end = 0;
	_ops['?'].left = true;
	_ops['?'].prior = -10;
	_ops['.'].prior = 0;
	_ops['+'].prior = 1;
	_ops['+'].left = true;
	_ops['*'].prior = 2;
	_ops['*'].left = true;
}

Ast::Ast(AbstractRef *ref, Context *ctx)
 : Ast(ObjRef(ref), ctx)
{

}

bool Ast::parse(const QString &cmd)
{
	_src = cmd;
	while (1) {
		Type t = next();
		if (t == Type::End) {
			return true;
		}
		if (t == Type::Unknown) {
			return false;
		}
		if (t == Type::WhiteSpace) {
			continue;
		}
		if (t == Type::Operator) {
			pushOp(str().at(0).toLatin1());
		}
		else if (t == Type::Name) {
			pushName(str());
		}
		else if (t == Type::Number) {
			ObjRef oo = ObjRef::fromVariant(str().toInt());
			vmDebug() << "Push" << oo;
			_heap.push(oo);
		}
		if (!_heap.isEmpty() && _heap.top().isError()) {
			return false;
		}
	}
}

Ast::Type Ast::next()
{
	_pos = _end;
	if (_pos >= _src.size()) {
		return Type::End;
	}
	if (_src.at(_end).isSpace()) {
		while (_end < _src.size() && _src.at(_end).isSpace()) {
			_end++;
		}
		return Type::WhiteSpace;
	}
	if (_ops.contains(_src.at(_end))) {
		_end++;
		return Type::Operator;
	}
	if (_src.at(_end).isDigit()) {
		while (_end < _src.size() && _src.at(_end).isNumber()) {
			_end++;
		}
		return Type::Number;
	}
	while (_end < _src.size() && (_src.at(_end) == '_' || _src.at(_end).isLetterOrNumber())) {
		_end++;
	}
	if (is_incomplete && _end == _src.size()) {
		return Type::End;
	}
	if (_end == _pos) {
		vmWarning() << "Cannot parse" << remainStr();
		return Type::Unknown;
	}
	return Type::Name;
}

QString Ast::str() const
{
	return _src.mid(_pos, _end-_pos);
}

QString Ast::remainStr() const
{
	return _src.mid(_pos);
}

void Ast::dump()
{
	QStringList hs;
	for (auto it=_heap.begin();it != _heap.end();++it) {
		hs << (*it)->displayName();
	}
	QString ho;
	for (auto it=_op.begin();it != _op.end();++it) {
		ho.append(*it);
	}
	TermOut(_ctx->cout()) << "Heap:" << hs.join(',') << " op: " << ho << '\n';
}

void Ast::run()
{
	dump();
	while (!_op.isEmpty()) {
		doOp(_op.pop());
	}
	dump();
	if (!_op.isEmpty() || _heap.size() > 1) {
		_ctx->ctx_err("not fully parse");
		return;
	}
	if (_heap.isEmpty()) {
		return;
	}
	ObjRef oo = _heap.pop();
	vmDebug() << "Exec" << oo;
	QVariant ret = oo->exec(QStringList());
	if (ret.isValid()) {
		TermOut out(_ctx->cout());
		out << ret << '\n';
	}
	else {
		_ctx->ctx_err(oo->displayName());
		//TODO Console::err() << ref->displayName() << '\n';
	}
}

QStringList Ast::complete(const QString &prefix)
{
	if (_heap.isEmpty()) {
		return _root->ls(prefix);
	}
	else {
		return _heap.top()->ls(prefix);
	}
}

void Ast::pushOp(QChar op)
{
	while (_ops.value(op).left && !_op.isEmpty() && _ops.value(_op.top()).left
		&& _ops.value(op).prior <= _ops.value(_op.top()).prior) {
		doOp(_op.pop());
	}
	_op.push(op);
}

QVariant make_add(const ObjRef& a, const ObjRef& b)
{
	return a->exec(QStringList()).toInt() + b->exec(QStringList()).toInt();
}

//ObjRef operator+(const ObjRef& a, const ObjRef& b)
//{
//	return make_add(a, b);
//}

void Ast::doOp(QChar op)
{
	if (op == '+' && _heap.size() >= 2) {
		ObjRef b = _heap.pop();
		ObjRef a = _heap.pop();
		ObjRef oo = ObjRef::fromBinaryOp(make_add, a, b);
		vmDebug() << "Push" << oo;
		_heap.push(oo);
	}
	else if (op == '*' && _heap.size() >= 2) {
		ObjRef b = _heap.pop();
		ObjRef a = _heap.pop();
		QVariant c = a->exec(QStringList()).toInt() * b->exec(QStringList()).toInt();
		ObjRef oo = ObjRef::fromVariant(c);
		vmDebug() << "Push" << oo;
		_heap.push(oo);
	}
	else if (op == '?' && _heap.size() >= 1) {
		_heap.pop()->printdoc(_ctx->cout());
	}
	else {
		_ctx->ctx_err(QString("unknown operator %1").arg(op));
	}
	dump();
}

void Ast::pushName(const QString &str)
{
	if (!_op.isEmpty() && _op.top() == '.') {
		_op.pop();
		ObjRef oo = _heap.pop()->child(str);
		vmDebug() << "Switch" << oo;
		_heap.push(oo);
	}
	else {
		ObjRef oo = item(str);
		vmDebug() << "Push" << oo;
		_heap.push(oo);
	}
}

ObjRef Ast::item(const QString &name)
{
	return _root->child(name);
}

} // namespace vm
} // namespace qx
