#include "context.h"
#include "objref.h"
#include "tokenizer.h"
#include "env.h"

#include <QLoggingCategory>

namespace qx {
namespace vm {

Context::Context()
{

}

void Context::ctx_err(const QString &errmsg)
{
	vmWarning() << "Err:" << errmsg;
}

ContextVm::ContextVm(Context *parent)
	: _parent(parent)
{

}

bool ContextVm::parse(Tokenizer& t)
{
	//Tokenizer t(cmd);
	//heap.push(ObjRef(&m_objs));
	while (t.next()) {
		if (t.type() == Tokenizer::Type::Dot) {
			pushOp('.');
		}
		else if (t.type() == Tokenizer::Type::Name) {
			pushName(t.str());
		}
		if (!_heap.isEmpty() && _heap.top().isError()) {
			return false;
		}
	}
	return true;
	//prefix = t.remainStr();
	//return prefix.isEmpty();
}

QStringList ContextVm::complete(const QString& prefix)
{
	if (_heap.isEmpty()) {
		return Env::instance()->rootRef().ls(prefix);
	}
	else {
		return _heap.top()->ls(prefix);
	}
}

QTextStream& write(QTextStream& out, const QVariant& v)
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

void ContextVm::run()
{
	if (!_op.isEmpty() || _heap.size() > 1) {
		ctx_err("not fully parse");
		return;
	}
	if (_heap.isEmpty()) {
		return;
	}
	ObjRef oo = _heap.pop();
	vmDebug() << "Exec" << oo;
	QVariant ret = oo->exec(QStringList());
	if (ret.isValid()) {
		write(ctx_out(), ret) << '\n';
	}
	else {
		ctx_err(oo->displayName());
		//TODO Console::err() << ref->displayName() << '\n';
	}
}

QTextStream &ContextVm::ctx_out()
{
	Q_CHECK_PTR(_parent);
	//if (_parent) {
		return _parent->ctx_out();
	//}
}

void ContextVm::pushOp(char op)
{
	_op.push(op);
}

void ContextVm::pushName(const QString &str)
{
	if (!_op.isEmpty() && _op.top() == '.') {
		_op.pop();
		ObjRef oo = _heap.pop()->child(str);
		vmDebug() << "Switch" << oo;
		_heap.push(oo);
	}
	else {
		ObjRef oo = Env::instance()->rootRef().child(str);
		vmDebug() << "Push" << oo;
		_heap.push(oo);
	}
}

} // namespace vm
} // namespace qx
