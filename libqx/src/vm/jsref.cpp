#include "jsref.h"
#include "../scriptengine.h"

#include <QJSValueIterator>
#include <QLoggingCategory>

namespace qx {
namespace vm {

ObjRef QJSRef::create(const QJSValue &js)
{
	QJSRef* r = new QJSRef;
	r->val = js;
	return ObjRef(r);
}

ObjRef QJSRef::member(const QString &n) const
{
	return QJSRef::create(val.property(n));
}

QStringList QJSRef::ls(const QString &prefix) const
{
	QStringList ret;
	{
		QJSValueIterator it(val.prototype());
		if (!it.hasNext()) {
			vmInfo() << val.toString();
		}
		while (it.hasNext()) {
			it.next();
			if (it.name() == "chapters") {
				continue;
			}
			if (prefix.isEmpty() || it.name().startsWith(prefix)) {
				ret << it.name();
			}
		}
	}
	{
		QJSValueIterator it(val);
		if (!it.hasNext()) {
			qInfo() << val.toString();
		}
		while (it.hasNext()) {
			it.next();
			if (it.name() == "chapters") {
				continue;
			}
			if (prefix.isEmpty() || it.name().startsWith(prefix)) {
				ret << it.name();
			}
		}
	}
	return ret;
}

QVariant QJSRef::eval(Context* ctx)
{
	Q_UNUSED(ctx)
	QJSValue ret = val.call();
	return ret.toString();
}

QString QJSRef::displayName() const
{
	return val.toString();
}

ScriptRef::ScriptRef(ScriptEngine *eng)
	: m_eng(eng)
{

}

QVariant ScriptRef::eval(Context *ctx)
{
	// join strings
	QString source;
	for (auto it=_src.begin();it != _src.end();++it) {
		source += (*it)->eval(ctx).toString();
	}
	vmInfo() << "Script:" << source;
	QJSValue ret = m_eng->evaluate(source);
	//TODO: check errors
	return ret.toVariant();
}

QString ScriptRef::displayName() const
{
	return QString("{script}");
}

void ScriptRef::add(const ObjRef &ref)
{
	_src.append(ref);
}

} // namespace vm
} // namespace qx
