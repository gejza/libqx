#include "objref.h"
#include "log.h"

#include <QMetaProperty>
#include <QMetaMethod>
#include <QTextStream>
#include <QJSValue>
#include <QJSValueIterator>

namespace qx {

class QJSRef : public QDataRef
{
public:
	QJSRef() {}
	QJSValue val;
	ObjRef findChild(const QStringList& n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

QDataRef::QDataRef()
{
}

QDataRef::~QDataRef()
{
}

ObjRef QDataRef::findChild(const QStringList &n) const
{
	if (n.isEmpty()) {
		return ObjRef(this);
	}
	return ObjRef::fromError(QString("Ref error: %2 in %1 not defined").arg(displayName()).arg(n.value(0)));
}

ObjRef QObjectRef::findChild(const QStringList &n) const
{
	if (n.isEmpty()) {
		return ObjRef(const_cast<QObjectRef*>(this));
	}
	Q_ASSERT(!n.value(0).isEmpty());
	QObject* o = obj->findChild<QObject*>(n.value(0), Qt::FindDirectChildrenOnly);
	if (o) {
		return ObjRef::fromObject(o)->findChild(n.mid(1));
	}
	int pidx = obj->metaObject()->indexOfProperty(n.value(0).toUtf8().constData());
	if (pidx >= 0) {
		return ObjRef::fromProperty(obj, pidx)->findChild(n.mid(1));
	}
	int midx = obj->metaObject()->indexOfMethod(n.value(0).toUtf8().constData());
	if (midx >= 0) {
		return ObjRef::fromMethod(obj, midx)->findChild(n.mid(1));
	}
	return ObjRef::fromError(QString("Ref error: no %1 in %2").arg(n.value(0)).arg(displayName()));
}

QStringList QObjectRef::ls(const QString &prefix) const
{
	QStringList ret;
	for (int i=0;i < obj->metaObject()->propertyCount();++i) {
		QString pn = QString::fromLatin1(obj->metaObject()->property(i).name());
		if (prefix.isNull() || pn.startsWith(prefix)) {
			ret << pn;
		}
	}
	for (int i=0;i < obj->metaObject()->methodCount();++i) {
		QString pn = QString::fromLatin1(obj->metaObject()->method(i).methodSignature());
		if (prefix.isNull() || pn.startsWith(prefix)) {
			ret << pn;
		}
	}
	for (QObject* ch : obj->children()) {
		if (!ch->objectName().isEmpty() && (prefix.isEmpty() || ch->objectName().startsWith(prefix))) {
			ret << ch->objectName();
		}
	}
	return ret;
}


QVariant QObjectRef::exec(const QStringList &args)
{
	Q_UNUSED(args)
	return QVariant::fromValue(obj);
}

QString QObjectRef::displayName() const
{
	return objectName(obj);
}

QString QObjectRef::objectName(QObject *obj)
{
	if (!obj->objectName().isEmpty()) {
		return QString("%1(0x%2,%3)").arg(obj->metaObject()->className()).arg((qintptr)obj, 0, 16).arg(obj->objectName());
	}
	else {
		return QString("%1(%2)").arg(obj->metaObject()->className()).arg((qintptr)obj, 0, 16);
	}
}

QStringList QPropertyRef::ls(const QString &prefix) const
{
	Q_UNUSED(prefix)
	return QStringList();
}

QVariant QPropertyRef::exec(const QStringList &args)
{
	if (obj) {
		if (args.isEmpty()) {
			return obj->metaObject()->property(index).read(obj);
		}
		else {
			return obj->metaObject()->property(index).write(obj, args.value(0));
		}
	}
	return QVariant();
}

QString QPropertyRef::displayName() const
{
	return obj->metaObject()->property(index).name();
}

QStringList QMethodRef::ls(const QString &prefix) const
{
	Q_UNUSED(prefix)
	return QStringList();
}

QVariant QMethodRef::exec(const QStringList &args)
{
	Q_UNUSED(args)
	if (obj) {
		QMetaMethod m = obj->metaObject()->method(index);
		qInfo() << "Runing method" << m.name() << "with tag" << m.tag();
		//return obj->metaObject()->method(index).methodSignature();
		return obj->metaObject()->method(index).invoke(obj);
	}
	return QVariant();
}

QString QMethodRef::displayName() const
{
	return obj->metaObject()->method(index).methodSignature();
}

ObjRef QObjectListRef::findChild(const QStringList &n) const
{
	if (n.isEmpty()) {
		return ObjRef(this);
	}
	auto it = objs.find(n.value(0));
	if (it != objs.end()) {
		return it.value()->findChild(n.mid(1));
	}
//	for (auto it=objs.begin();it != objs.end();++it) {
//		if (it->name == n.value(0)) {
//			return ObjRef::fromObject(it->obj)->findChild(n.mid(1));
//		}
//	}
	return ObjRef::fromError(QString("Ref error: %1 not found").arg(n.value(0)));
}

QStringList QObjectListRef::ls(const QString &prefix) const
{
	QStringList ret;
	for (auto it=objs.begin();it != objs.end();++it) {
		if (prefix.isEmpty() || it.key().startsWith(prefix)) {
			ret << it.key();
		}
	}
	return ret;
}

QVariant QObjectListRef::exec(const QStringList &args)
{
	Q_UNUSED(args)
	return QVariant();
}

QString QObjectListRef::displayName() const
{
	return QString("<global>");
}

ObjRef ObjRef::fromProperty(QObject *o, int idx) {
	QPropertyRef* r = new QPropertyRef;
	r->obj = o;
	r->index = idx;
	return ObjRef(r);
}

ObjRef ObjRef::fromJsValue(const QJSValue &js)
{
	QJSRef* r = new QJSRef;
	r->val = js;
	return ObjRef(r);
}

bool ObjRef::isError() const
{
	return value<QErrorRef>() != nullptr;
}

ObjRef ObjRef::fromError(const QString &err)
{
	return ObjRef(new QErrorRef(err));
}

ObjRef ObjRef::fromObject(QObject *o) {
	QObjectRef* r = new QObjectRef(o);
	return ObjRef(r);
}

ObjRef ObjRef::fromMethod(QObject *o, int idx) {
	QMethodRef* r = new QMethodRef;
	r->obj = o;
	r->index = idx;
	return ObjRef(r);
}

ObjRef QJSRef::findChild(const QStringList &n) const
{
	if (n.isEmpty()) {
		return ObjRef(this);
	}
	return ObjRef::fromJsValue(val.property(n.value(0)))->findChild(n.mid(1));
}

QStringList QJSRef::ls(const QString &prefix) const
{
	QStringList ret;
	{
		QJSValueIterator it(val.prototype());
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

QVariant QErrorRef::exec(const QStringList &)
{
	return QString("Error object cannot be called");
}

} // namespace qx
