#include "ast.h"
#include "context.h"
#include "jsref.h"
#include "ref.h"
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
	else if (op == ',') {
		if (heap.size() >= 2 && heap.at(heap.size()-2).value<CallRef>()) {
			ObjRef arg = heap.pop();
			heap.top().value<CallRef>()->add(arg);
		}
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

	pushMode(Scanner::Mode::Basic);
}

Ast::Ast(AbstractRef *ref, Context *ctx)
 : Ast(ObjRef(ref), ctx)
{

}

ObjRef Ast::parse(const QString &cmd, bool incomplete)
{
	_sc = cmd;
	vmInfo() << "Parse:" << cmd;
	_sc._incomplete = incomplete;
	++_sc;
	while (_sc != Type::Unfinished && _sc != Type::End && !_stack.isError()) {
		if (_sc == Type::WhiteSpace) {
			++_sc;
			continue;
		}
		if (_sc == Type::Unknown) {
			return ErrorRef::create(tr("Unknown token %1").arg(remainStr()));
		}
		// is expression
		return parseExpression();
	}
	return _root;
}

ObjRef Ast::unaryExpression()
{
	vmFunc();
	while (_sc == Type::WhiteSpace) {
		++_sc;
	}
	if (_sc == Type::Number) {
		ObjRef oo = new ValueRef<int>(_sc.str().toInt());
		//ObjRef oo = VariantRef::create(str().toInt());
		oo->_range = _sc.range();
		vmDebug() << "Exp" << oo;
		//st.heap.push(oo);
		++_sc;
		return oo;
	}
	if (_sc == Type::String) {
		ObjRef oo = new ValueRef<QString>(_sc.str());
		//ObjRef oo = VariantRef::create(str().toInt());
		oo->_range = _sc.range();
		vmDebug() << "Exp" << oo;
		//st.heap.push(oo);
		++_sc;
		return oo;
	}
	if (_sc == Type::BeginParences) {
		++_sc;
		ObjRef ret = parseExpression();
		if (ret.isError() || _sc == Type::Unfinished) {
			return ret;
		}
		if (_sc != Type::EndParences) {
			return ErrorRef::create(tr("Missing )"));
		}
		++_sc;
		return ret;
	}
	if (_sc == Type::ScriptBegin) {
		int pos = _sc.range().beg;
		pushMode(Scanner::Mode::JavaScript);
		++_sc;
		ObjRef s = parseScript();
		popMode();
		if (s.isError() || _sc == Type::Unfinished) {
			return s;
		}
		if (_sc != Type::ScriptEnd) {
			return  ErrorRef::create(tr("Missing }}"));
		}
		s->_range.beg = pos;
		s->_range.end = _sc.range().end;
		++_sc;
		return s;
	}
	if (_sc != Type::Name) {
		vmWarning() << "Syntax error: " << _sc << "{bt}";
		ObjRef e = ErrorRef::create(tr("syntax error"));
		e->_range = _sc.range();
		return e;
	}
	ObjRef val = item(_sc.str());
	vmDebug() << "Push" << val;
	++_sc;
	while (_sc != Type::End && !val.isError()) {
		if (_sc == Type::Dot) {
			if (++_sc == Type::Unfinished) {
				return val;
			}
			if (_sc != Type::Name) {
				return ErrorRef::create(QString("unexpected %1").arg(_sc.str()));
			}
			QString pn = _sc.str();
			ObjRef ch = val->member(pn);
			ch->_range = _sc.range();
			vmDebug() << "Switch" << val << "to" << ch;
			val = ch;
			++_sc;
			continue;
		}
		else if (_sc == Type::BeginParences) {
			ObjRefT<CallRef> cl;
			cl = val.value<CallRef>();
			if (!cl) {
				return ErrorRef::create(QString("obj %1 not callable").arg(val->displayName()));
			}
			if (++_sc != Type::EndParences) {
				while (1) {
					ObjRef a = parseExpression();
					if (a.isError() || _sc == Type::Unfinished) {
						return a;
					}
					cl->add(a);
					if (_sc == Type::EndParences) {
						++_sc;
						break;
					}
					if (_sc != Type::Comma) {
						return ErrorRef::create(QString("unexpected %1").arg(_sc.str()));
					}
					++_sc;
				}
			}
		}
		break;
	}
	return val;
}

ObjRef Ast::parseExpression()
{
	vmFunc();
	Stack st;
	while (1) {
		st.heap.push(unaryExpression());
		if (st.heap.top().isError()) {
			return st.heap.top();
		}
		if (_sc == Type::Operator) {
			Op o;
			o._c = ops(_sc.str().at(0).toLatin1());
			o.range = _sc.range();
			//_sc._sc.range().beg = _sc.range().end;
			st.pushOp(o);
			++_sc;
		}
		else if (_sc == Type::HelpMark) {
			ObjRef r = st.pop();
			st.push(ObjRef(new HelpRef(r)));
			++_sc;
			break;
		}
		else {
			break;
		}
	}
	st.finish();
	return st.get();
}


ObjRef Ast::parseScript()
{
	vmFunc();
	ObjRefT<ScriptRef> sr;
	sr = new ScriptRef(ScriptEngine::instance());
	while (1) {
		if (_sc == Type::String) {
			ObjRef r = new ValueRef<QString>(_sc.str());
			r->_range = _sc.range();
			sr->add(r);
			++_sc;
		}
		else if (_sc == Type::BasicBegin) {
			pushMode(Scanner::Mode::Basic);
			++_sc;
			ObjRef ex = parseExpression();
			popMode();
			if (ex.isError()) {
				return ex;
			}
			if (_sc != Type::BasicEnd) {
				return ErrorRef::create(tr("Missing %}"));
			}
			sr->add(ex);
			++_sc;
		}
		else {
			break;
		}
	}
	return sr.data();
}

QString Ast::remainStr() const
{
	return _sc.remainStr();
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

void Ast::pushMode(Scanner::Mode m)
{
	vmDebug() << "Switch to mode" << (int)m;
	_modes.push(m);
	_sc.setMode(m);
}

void Ast::popMode()
{
	Q_ASSERT(!_modes.isEmpty());
	_modes.pop();
	vmDebug() << "Switch to mode" << (int)mode();
	_sc.setMode(mode());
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
		//_pos = _sc.range().end;
		if (_stack.heap.isEmpty()) {
			_stack.heap.push(ErrorRef::create("syntax err '.'"));
			return;
		}
		Type nt = ++_sc;
		if (nt == Type::Name) {
			ObjRef p = _stack.heap.pop();
			QString pn = _sc.str();
			ObjRef ch = p->member(pn);
			ch->_range = _sc.range();
			vmDebug() << "Switch" << p << "to" << ch;
			_stack.heap.push(ch);
			return;
		}
		if (nt == Type::End || nt == Type::Unfinished) {
			return;
		}
		_stack.heap.push(ErrorRef::create(QString("unexpected %1").arg(_sc.str())));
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
