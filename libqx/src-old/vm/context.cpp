#include "context.h"
#include "objref.h"
#include "env.h"
#include "../io/stdstream.h"

#include <QLoggingCategory>

namespace qx {
namespace vm {

Context::Context(Context *parent)
	: _parent(parent)
{

}

void Context::ctx_err(const QString &errmsg)
{
	vmWarning() << "Err:" << errmsg;
}

QIODevice *Context::cout()
{
	Q_CHECK_PTR(_parent);
	//if (_parent) {
		return _parent->cout();
	//}
}

#if 0
ContextVm::ContextVm(ObjRef root, Context *parent)
	: Super(parent), _root(root)
{

}

ContextVm::ContextVm(AbstractRef *ref, Context *parent)
	: Super(parent), _root(ref)
{

}

bool ContextVm::parse(const QString &cmd)
{
	//Tokenizer t(cmd);
	//heap.push(ObjRef(&m_objs));
	t._str.append(cmd);
	while (t.next()) {
		if (t.type() == Tokenizer::Type::Dot) {
			pushOp('.');
		}
		else if (t.type() == Tokenizer::Type::Help) {
			pushOp('?');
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
		return _root->ls(prefix);
	}
	else {
		return _heap.top()->ls(prefix);
	}
}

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
		TermOut out(cout());
		out << ret << '\n';
	}
	else {
		ctx_err(oo->displayName());
		//TODO Console::err() << ref->displayName() << '\n';
	}
}

ObjRef ContextVm::item(const QString &name)
{
	return _root->child(name);
}

void ContextVm::dump()
{
	QStringList hs;
	for (auto it=_heap.begin();it != _heap.end();++it) {
		hs << (*it)->displayName();
	}
	QString ho;
	for (auto it=_op.begin();it != _op.end();++it) {
		ho.append(*it);
	}
	TermOut(cout()) << "Heap:" << hs.join(',') << " op: " << ho << '\n';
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
		ObjRef oo = item(str);
		vmDebug() << "Push" << oo;
		_heap.push(oo);
	}
}
#endif

ContextStdOut::ContextStdOut(Context *parent)
	: Super(parent)
{

}

QIODevice *ContextStdOut::cout()
{
	//static io::StdStream o;
	//return &o;
	Q_ASSERT(!"uninplemented");
	return nullptr;
}

CallContext::CallContext(Context *parent)
	: Super(parent)
{

}

} // namespace vm
} // namespace qx
