#include "ast.h"
#include "context.h"
#include "../iostream.h"

#include <QLoggingCategory>
#include <QtMath>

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
	_ops << OpCaps('?', OpCaps::Asoc::Left, -10);
	_ops << OpCaps('.', OpCaps::Asoc::Left, 10);
	_ops << OpCaps('+', OpCaps::Asoc::Left, 1);
	_ops << OpCaps('-', OpCaps::Asoc::Left, 1);
	_ops << OpCaps('*', OpCaps::Asoc::Left, 3);
	_ops << OpCaps('/', OpCaps::Asoc::Left, 3);
	_ops << OpCaps('^', OpCaps::Asoc::Right, 5);

	_ops << OpCaps('(', OpCaps::Asoc::Begin, 0);
	_ops << OpCaps(')', OpCaps::Asoc::End, 0);
	_ops << OpCaps(',', OpCaps::Asoc::Left, -20);
}

Ast::Ast(AbstractRef *ref, Context *ctx)
 : Ast(ObjRef(ref), ctx)
{

}

bool Ast::isError() const
{
	return !_heap.isEmpty() && _heap.top().isError();
}

QString Ast::errorString() const
{
	Q_ASSERT(isError());
	return _heap.top()->displayName();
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
			Op o;
			o._c = ops(str().at(0).toLatin1());
			o.beg = _pos;
			o.end = _end;
			_pos = _end;
			pushOp(o);
		}
		else if (t == Type::Name) {
			pushName(str());
		}
		else if (t == Type::Number) {
			ObjRef oo = VariantRef::create(str().toInt());
			oo->_beg_src = _pos;
			oo->_end_src = _end;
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
	if (_end >= _src.size()) {
		return Type::End;
	}
	_pos = _end;
	if (_src.at(_end).isSpace()) {
		while (_end < _src.size() && _src.at(_end).isSpace()) {
			_end++;
		}
		return Type::WhiteSpace;
	}
	if (ops(_src.at(_end)) != _ops.end()) {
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
		hs << (*it)->dumpAll();
	}
	QString ho;
	for (auto it=_op.begin();it != _op.end();++it) {
		ho.append(it->str());
	}
	TermOut(_ctx->cout()) << "Heap:" << hs.join('|') << " op: " << ho << '\n';
}

void Ast::run()
{
	finish();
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

void Ast::finish()
{
	dump();
	while (!_op.isEmpty()) {
		doOp(_op.pop());
	}
	dump();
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

ObjRef Ast::value()
{
	finish();
	if (_heap.isEmpty()) {
		return _root;
	}
	else {
		return _heap.top();
	}
}

void Ast::dumpDot(QTextStream &out)
{
	out << "graph ast {\n";
	// d
	for (auto it=_heap.begin();it != _heap.end();++it) {
		(*it)->dumpDot(out);
	}

	out << "}\n";
}

void Ast::pushOp(Op op)
{
	if (op == '.') {
		//_pos = _end;
		if (_heap.isEmpty()) {
			_heap.push(ErrorRef::create("syntax err '.'"));
			return;
		}
		Type nt = next();
		if (nt == Type::Name) {
			ObjRef p = _heap.pop();
			QString pn = str();
			ObjRef ch = p->child(pn);
			ch->_beg_src = _pos;
			ch->_end_src = _end;
			vmDebug() << "Switch" << p << "to" << ch;
			_heap.push(ch);
			return;
		}
		if (nt == Type::End) {
			return;
		}
		_heap.push(ErrorRef::create(QString("unexpected %1").arg(str())));
		return;
	}
	if (op == '(') {
		_op.push(op);
		return;
	}
	if (op == ')') {
		while (!_op.isEmpty() && _op.top() != '(') {
			dump();
			doOp(_op.pop());
		}
		if (_op.isEmpty()) {
			_heap.push(ErrorRef::create("start '(' missing"));
			return;
		}
		Q_ASSERT(_op.top() == '(');
		_op.pop();
		return;
	}

	while (!_op.isEmpty() && op.nomore(_op.top())) {
		dump();
		doOp(_op.pop());
	}
	_op.push(op);
}

//ObjRef operator+(const ObjRef& a, const ObjRef& b)
//{
//	return make_add(a, b);
//}

void Ast::doOp(Op op)
{
	if (QString("+-*/^").indexOf(op._c->_c) >= 0 && _heap.size() >= 2) {
		auto a = popTwo();
		vmDebug() << "Process" << a.first << op.str() << a.second;
		ObjRef oo = MathOpRef::create(op._c->_c, a.first, a.second);
		oo->_beg_src = op.beg;
		oo->_end_src = op.end;
		vmDebug() << "Push" << oo;
		_heap.push(oo);
	}
	else if (op == '?' && _heap.size() >= 1) {
		_heap.pop()->printdoc(_ctx->cout());
	}
	else {
		_ctx->ctx_err(QString("unknown operator %1").arg(op.str()));
		Q_ASSERT(!"unknown operator");
	}
	dump();
}

void Ast::pushName(const QString &str)
{
//	if (!_op.isEmpty() && _op.top() == '.') {
//		_op.pop();
//		ObjRef oo = _heap.pop()->child(str);
//		vmDebug() << "Switch" << oo;
//		_heap.push(oo);
//	}
//	else {
		ObjRef oo = item(str);
		vmDebug() << "Push" << oo;
		_heap.push(oo);
//	}
}

QPair<ObjRef, ObjRef> Ast::popTwo()
{
	Q_ASSERT(_heap.size() >= 2);
	ObjRef b = _heap.pop();
	ObjRef a = _heap.pop();
	return qMakePair(a, b);
}

ObjRef Ast::item(const QString &name)
{
	return _root->child(name);
}

} // namespace vm
} // namespace qx
