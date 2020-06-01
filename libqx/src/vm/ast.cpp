#include "ast.h"
#include "context.h"
#include "jsref.h"
#include "../iostream.h"
#include "../scriptengine.h"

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

void Stack::doOp(Op op)
{
	if (QString("+-*/^").indexOf(op._c->_c) >= 0 && heap.size() >= 2) {
		auto a = popTwo();
		vmDebug() << "Process" << a.first << op.str() << a.second;
		ObjRef oo = MathOpRef::create(op._c->_c, a.first, a.second);
		oo->_range = op.range;
		vmDebug() << "Push" << oo;
		heap.push(oo);
	}
//	else if (op == '?' && heap.size() >= 1) {
//		heap.pop()->printdoc(_ctx->cout());
//	}
	else {
		//_ctx->ctx_err(QString("unknown operator %1").arg(op.str()));
		vmWarning() << "unknown operator" << op.str();
		Q_ASSERT(!"unknown operator");
	}
}

QPair<ObjRef, ObjRef> Stack::popTwo()
{
	Q_ASSERT(heap.size() >= 2);
	ObjRef b = heap.pop();
	ObjRef a = heap.pop();
	return qMakePair(a, b);
}

bool Stack::isError() const
{
	return !heap.isEmpty() && heap.top().isError();
}

void Stack::finish()
{
	while (!op.isEmpty()) {
		doOp(op.pop());
	}
}

ObjRef Stack::get()
{
	finish();
	if (heap.isEmpty()) {
		return ErrorRef::create(Ast::tr("Parse error: heap is empty"));
	}
	if (heap.size() > 1) {
		return ErrorRef::create(Ast::tr("Parse error: heap has %1 tokens").arg(heap.size()));
	}
	return heap.pop();
}

void Stack::pushOp(Op op2)
{
	while (!op.isEmpty() && op2.isLess(op.top())) {
		//dump();
		doOp(op.pop());
	}
	op.push(op2);
}

Ast::Ast(ObjRef root, Context *ctx)
	: _ctx(ctx), _root(root)
{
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

	pushMode(Mode::Basic);
}

Ast::Ast(AbstractRef *ref, Context *ctx)
 : Ast(ObjRef(ref), ctx)
{

}

ObjRef Ast::parse(const QString &cmd, bool incomplete)
{
	_src = cmd;
	is_incomplete = incomplete;
	_expec_expres = true;
	while (1) {
		Type t = shift();
		if (t == Type::Unfinished) {
			return !_stack.heap.isEmpty() ? _stack.heap.top() : _root;
		}
		if (t == Type::End) {
			break;
		}
		if (t == Type::Unknown) {
			return ErrorRef::create(tr("Unknown token %1").arg(remainStr()));
		}
		if (t == Type::WhiteSpace) {
			continue;
		}
		if (t == Type::Operator) {
			Op o;
			o._c = ops(str().at(0).toLatin1());
			o.range = range();
			_range.beg = _range.end;
			pushOp(o);
		}
		else if (t == Type::Name) {
			ObjRef oo = item(str());
			vmDebug() << "Push" << oo;
			_stack.heap.push(oo);
			//pushName(str());
		}
		else if (t == Type::Number) {
			ObjRef oo = new ValueRef<int>(str().toInt());
			//ObjRef oo = VariantRef::create(str().toInt());
			oo->_range = _range;
			vmDebug() << "Push" << oo;
			_stack.heap.push(oo);
		}
		else if (t == Type::ScriptBegin) {
			int pos = _range.beg;
			ObjRef s = parseScript();
			s->_range.beg = pos;
			s->_range.end = _range.end;
			_stack.heap.push(s);
		}
		else {
			return ErrorRef::create(tr("Not implemented token %1").arg((int)t));
		}
		if (!_stack.heap.isEmpty() && _stack.heap.top().isError()) {
			return _stack.heap.top();
		}
	}
	return _stack.get();
}

bool Ast::isNext(const char *str, int p) const
{
	while (*str && p < _src.size()) {
		if (_src.at(p) != *str) {
			return false;
		}
		str++;
		p++;
	}
	return *str == 0;
}

Ast::Type Ast::shift()
{
	if (_range.end >= _src.size()) {
		return is_incomplete ? Type::Unfinished : Type::End;
	}
	_range.beg = _range.end;

	if (mode() == Mode::JavaScript) {
		int p = _range.end;
		while (p < _src.size() && !isNext("}}", p) && !isNext("{%", p) && (p-_range.end) < 4) {
			p++;
		}
		if (p != _range.end) {
			_range.end = p;
			return Type::String;
		}
		if (isNext("}}", p)) {
			_range.end += 2;
			return Type::ScriptEnd;
		}
		if (isNext("{%", p)) {
			_range.end += 2;
			return Type::BasicBegin;
		}
		Q_ASSERT(!"unreached");
	}

	if (_src.at(_range.end).isSpace()) {
		while (_range.end < _src.size() && _src.at(_range.end).isSpace()) {
			_range.end++;
		}
		return Type::WhiteSpace;
	}

	if (isNext("{{", _range.end)) {
		_range.end += 2;
		return Type::ScriptBegin;
	}

//	if (isNext("(", _range.end)) {
//		_range.end++;
//		return Type::BeginParences;
//	}
//	if (isNext(")", _range.end)) {
//		_range.end++;
//		return Type::EndParences;
//	}

	if (ops(_src.at(_range.end)) != _ops.end()) {
		_range.end++;
		return Type::Operator;
	}
	if (_src.at(_range.end).isDigit()) {
		while (_range.end < _src.size() && _src.at(_range.end).isNumber()) {
			_range.end++;
		}
		return Type::Number;
	}
	while (_range.end < _src.size() && (_src.at(_range.end) == '_' || _src.at(_range.end).isLetterOrNumber())) {
		_range.end++;
	}
	if (is_incomplete && _range.end == _src.size()) {
		return Type::Unfinished;
	}
	if (_range.isEmpty()) {
		vmWarning() << "Cannot parse" << remainStr();
		return Type::Unknown;
	}
	return Type::Name;
}

QString Ast::str() const
{
	return _src.mid(_range.beg, _range.size());
}

QString Ast::remainStr() const
{
	return _src.mid(_range.beg);
}

void Stack::dump(QTextStream& out)
{
	QStringList hs;
	for (auto it= heap.begin();it !=  heap.end();++it) {
		hs << (*it)->dumpAll();
	}
	QString ho;
	for (auto it= op.begin();it !=  op.end();++it) {
		ho.append(it->str());
	}
	out << "Heap:" << hs.join('|') << " op: " << ho << '\n';
}

ObjRef Ast::parseScript()
{
	pushMode(Mode::JavaScript);
	ObjRefT<ScriptRef> sr;
	sr = new ScriptRef(ScriptEngine::instance());
	while (1) {
		Type t = shift();
		if (t == Type::End) {
			return ErrorRef::create(tr("Missing }}"));
		}
		if (t == Type::Unfinished) {
			return sr.data();
		}
		if (t == Type::ScriptEnd) {
			popMode();
			return sr.data();
		}
		if (t ==  Type::String) {
			ObjRef r = new ValueRef<QString>(str());
			r->_range = range();
			sr->add(r);
		}
		else {
			return ErrorRef::create(tr("Not implemented token %1").arg((int)t));
		}
//		if (!_stack.heap.isEmpty() && _stack.heap.top().isError()) {
//			return _stack.heap.top();
//		}
	}
	Q_UNREACHABLE();
}

void Ast::pushMode(Ast::Mode m)
{
	vmDebug() << "Switch to mode" << (int)m;
	_modes.push(m);
}

void Ast::popMode()
{
	Q_ASSERT(!_modes.isEmpty());
	_modes.pop();
	vmDebug() << "Switch to mode" << (int)mode();
}

//ObjRef operator+(const ObjRef& a, const ObjRef& b)
//{
//	return make_add(a, b);
//}

void Ast::pushName(const QString &str)
{
//	if (!_stack.op.isEmpty() && _stack.op.top() == '.') {
//		_stack.op.pop();
//		ObjRef oo = _stack.heap.pop()->child(str);
//		vmDebug() << "Switch" << oo;
//		_stack.heap.push(oo);
//	}
//	else {
		ObjRef oo = item(str);
		vmDebug() << "Push" << oo;
		_stack.heap.push(oo);
		//	}
}

void Ast::pushOp(Op op)
{
	if (op == '.') {
		//_pos = _range.end;
		if (_stack.heap.isEmpty()) {
			_stack.heap.push(ErrorRef::create("syntax err '.'"));
			return;
		}
		Type nt = shift();
		if (nt == Type::Name) {
			ObjRef p = _stack.heap.pop();
			QString pn = str();
			ObjRef ch = p->member(pn);
			ch->_range = range();
			vmDebug() << "Switch" << p << "to" << ch;
			_stack.heap.push(ch);
			return;
		}
		if (nt == Type::End || nt == Type::Unfinished) {
			return;
		}
		_stack.heap.push(ErrorRef::create(QString("unexpected %1").arg(str())));
		return;
	}
	else if (op == '(') {
		_stack.op.push(op);
		return;
	}
	if (op == ')') {
		while (!_stack.op.isEmpty() && _stack.op.top() != '(') {
			TermOut o(_ctx->cout());
			_stack.dump(o);
			_stack.doOp(_stack.op.pop());
		}
		if (_stack.op.isEmpty()) {
			_stack.heap.push(ErrorRef::create("start '(' missing"));
			return;
		}
		Q_ASSERT(_stack.op.top() == '(');
		_stack.op.pop();
		return;
	}
	_stack.pushOp(op);
}

ObjRef Ast::item(const QString &name)
{
	return _root->member(name);
}

} // namespace vm
} // namespace qx
