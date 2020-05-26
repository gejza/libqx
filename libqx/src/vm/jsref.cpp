#include "jsref.h"

#include <QJSValueIterator>
#include <QLoggingCategory>

namespace qx {
namespace vm {

ObjRef ObjRef::fromJsValue(const QJSValue &js)
{
	QJSRef* r = new QJSRef;
	r->val = js;
	return ObjRef(r);
}

ObjRef QJSRef::child(const QString &n) const
{
	return ObjRef::fromJsValue(val.property(n));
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

QVariant QJSRef::exec(const QStringList &args)
{
	Q_UNUSED(args)
	QJSValue ret = val.call();
	return ret.toString();
}

QString QJSRef::displayName() const
{
	return val.toString();
}

} // namespace vm
} // namespace qx
