#include "objref.h"

#include "../utils.h"
#include "../iostream.h"

#include <QMetaProperty>
#include <QDebug>
#include <QLoggingCategory>
#include <QSize>
#include <QRect>

namespace qx {
namespace vm {

Q_LOGGING_CATEGORY(vmLog, "qx.vm", QtInfoMsg)

AbstractRef::AbstractRef()
{
}

AbstractRef::~AbstractRef()
{
}

ObjRef AbstractRef::child(const QString &n) const
{
	return ObjRef::fromError(QString("Ref error: %2 in %1 not defined").arg(displayName()).arg(n));
}

ObjRef AbstractRef::findChild(const QStringList &n) const
{
	if (n.isEmpty()) {
		return ObjRef(this);
	}
	return child(n.value(0))->findChild(n.mid(1));
}

ObjRef AbstractRef::value() const
{
	return ObjRef(this);
}

void AbstractRef::printdoc(QIODevice *out) const
{
	TermOut o(out);
	o << "ObjRef=" << displayName() << "\n";
}

ObjRef QObjectRef::child(const QString &n) const
{
	Q_ASSERT(!n.isEmpty());
	QObject* o = obj->findChild<QObject*>(n, Qt::FindDirectChildrenOnly);
	if (o) {
		return ObjRef::fromObject(o);
	}
	int pidx = metaObject()->indexOfProperty(n.toUtf8().constData());
	if (pidx >= 0) {
		return ObjRef::fromProperty(obj, pidx);
	}
	int midx = metaObject()->indexOfMethod(n.toUtf8().constData());
	if (midx >= 0) {
		return ObjRef::fromMethod(obj, midx);
	}
	return ObjRef::fromError(QString("Ref error: no %1 in %2").arg(n).arg(displayName()));
}

QStringList QObjectRef::ls(const QString &prefix) const
{
	QStringList ret;
	for (int i=0;i < metaObject()->propertyCount();++i) {
		QString pn = QString::fromLatin1(metaObject()->property(i).name());
		if (prefix.isNull() || pn.startsWith(prefix)) {
			ret << pn;
		}
	}
	for (int i=0;i < obj->metaObject()->methodCount();++i) {
		QString pn = QString::fromLatin1(metaObject()->normalizedSignature(metaObject()->method(i).methodSignature()));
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
	return Utils::objectName(obj);
}

void QObjectRef::printdoc(QIODevice *out) const
{
	Q_UNUSED(out)
	obj->dumpObjectInfo();
}

const QMetaObject *QObjectRef::metaObject() const
{
	return obj->metaObject();
}

ObjRef PropertyRef::child(const QString &n) const
{
	return value()->child(n);
}

QStringList PropertyRef::ls(const QString &prefix) const
{
	return value()->ls(prefix);
}

QVariant PropertyRef::exec(const QStringList &args)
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

QString PropertyRef::displayName() const
{
	return obj->metaObject()->property(index).name();
}

ObjRef PropertyRef::value() const
{
	return ObjRef::fromVariant(obj->metaObject()->property(index).read(obj));
}

void PropertyRef::printdoc(QIODevice *out) const
{
	TermOut o(out);
	o << obj->metaObject()->property(index).name() << " = " << obj->metaObject()->property(index).typeName();
}

QStringList MethodRef::ls(const QString &prefix) const
{
	Q_UNUSED(prefix)
	return QStringList();
}

QVariant MethodRef::exec(const QStringList &args)
{
	Q_UNUSED(args)
	if (obj) {
		QMetaMethod m = obj->metaObject()->method(index);
		vmInfo() << "Runing method" << m.name() << "with tag" << m.tag();
		//return obj->metaObject()->method(index).methodSignature();
		return obj->metaObject()->method(index).invoke(obj);
	}
	return QVariant();
}

QString MethodRef::displayName() const
{
	return obj->metaObject()->method(index).methodSignature();
}

ObjRef QObjectListRef::child(const QString &n) const
{
	auto it = objs.find(n);
	if (it != objs.end()) {
		return it.value();
	}
	return ObjRef::fromError(QString("Ref error: %1 not found").arg(n));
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
	PropertyRef* r = new PropertyRef;
	r->obj = o;
	r->index = idx;
	return ObjRef(r);
}

bool ObjRef::isError() const
{
	return value<ErrorRef>() != nullptr;
}

ObjRef ObjRef::fromError(const QString &err)
{
	return ObjRef(new ErrorRef(err));
}

ObjRef ObjRef::fromObject(QObject *o) {
	QObjectRef* r = new QObjectRef(o);
	return ObjRef(r);
}

ObjRef ObjRef::fromMethod(QObject *o, int idx) {
	MethodRef* r = new MethodRef;
	r->obj = o;
	r->index = idx;
	return ObjRef(r);
}

ObjRef ObjRef::fromVariant(const QVariant &v)
{
	if (v.canConvert<QObject*>()) {
		return ObjRef::fromObject(v.value<QObject*>());
	}
//	if (v.canConvert(QMetaType::QSize)) {
//		return ObjRef(new ValueRef<QSize>(v.toSize()));
//	}
	if (v.canConvert(QMetaType::QRect)) {
		return ObjRef(new ValueRef<QRect>(v.toRect()));
	}
	VariantRef* r = new VariantRef;
	r->val = v;
	return ObjRef(r);
}

ObjRef ObjRef::fromBinaryOp(ObjRef::BinaryOp op, const ObjRef &a, const ObjRef &b)
{
	return fromVariant(op(a, b));

	auto* ref = new BinaryOpRef();
	ref->_op = op;
	ref->a = a;
	ref->b = b;
	return ObjRef(ref);
}

QVariant ErrorRef::exec(const QStringList &)
{
	return QString("Error object cannot be called");
}

ObjRef to_child(const QSize& s, const QString &n)
{
	if (n == "width") {
		return ObjRef::fromVariant(s.width());
	}
	if (n == "height") {
		return ObjRef::fromVariant(s.height());
	}
	return ObjRef::fromError(QString("Ref error: %1 in QSize not defined").arg(n));
}

QStringList to_ls(const QSize& s)
{
	//TODO: move
	Q_UNUSED(s)
	return {"width", "height"};
}

QStringList filter(const QStringList& l, const QString& prefix)
{
	if (prefix.isEmpty()) {
		return l;
	}
	QStringList ret;
	for (QString s : l) {
		if (s.startsWith(prefix)) {
			ret << s;
		}
	}
	return ret;
}

ObjRef VariantRef::child(const QString &n) const
{
	if (val.canConvert(QMetaType::QSize)) {
		return to_child(val.toSize(), n);
	}
	return Super::child(n);
}

QStringList VariantRef::ls(const QString &prefix) const
{
	QStringList ret;
	if (val.canConvert(QMetaType::QSize)) {
		return filter(to_ls(val.toSize()), prefix);
	}
	return ret;
}

QVariant VariantRef::exec(const QStringList &args)
{
	Q_UNUSED(args);
	return val;
}

QString VariantRef::displayName() const
{
	return QString("%1:%2").arg(val.typeName()).arg(val.toString());
}

QStringList BinaryOpRef::ls(const QString &) const
{
	return {};
}

QVariant BinaryOpRef::exec(const QStringList &args)
{
	Q_UNUSED(args)
	return _op(a, b);
}

QString BinaryOpRef::displayName() const
{
	return "operator+";
}

ObjRef BinaryOpRef::value() const
{
	return ObjRef::fromVariant(_op(a,b));
}

void BinaryOpRef::printdoc(QIODevice *out) const
{
	a->printdoc(out);
	out->write("+");
	b->printdoc(out);
}

} // namespace vm
} // namespace qx
