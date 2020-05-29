#include "objref.h"
#include "bindobject.h"

#include "../utils.h"
#include "../iostream.h"

#include <QMetaProperty>
#include <QDebug>
#include <QLoggingCategory>
#include <QSize>
#include <QRect>
#include <cxxabi.h>
#include <QtMath>

namespace qx {
namespace vm {

Q_LOGGING_CATEGORY(vmLog, "qx.vm", QtInfoMsg)

AbstractRef::AbstractRef()
{
}

AbstractRef::~AbstractRef()
{
	//vmDebug() << "Deleting " << uniqName();
}

void AbstractRef::detach()
{
	if (!ref.deref()) {
		//vmDebug() << "Deleting " << d->uniqName();
		delete this;
	}
}

ObjRef AbstractRef::child(const QString &n) const
{
	return ErrorRef::create(QString("Ref error: %2 in %1 not defined").arg(displayName()).arg(n));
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

void AbstractRef::dumpDot(QTextStream &out) const
{
	out << " " << uniqName() << " [label=\"" << displayName() << "," << _beg_src << "," << _end_src << "\"];\n";
}

QString AbstractRef::dumpAll() const
{
	return displayName();
}

QVariant AbstractRef::eval(Context *ctx)
{
	Q_UNUSED(ctx);
	return exec(QStringList());
}

QString AbstractRef::uniqName() const
{
	if (_beg_src != _end_src) {
		return QString("T_%1_%2").arg(_beg_src).arg(_end_src);
	}
	return QString("R%1").arg((qintptr)this);
}

ObjRef QObjectRef::child(const QString &n) const
{
	Q_ASSERT(!n.isEmpty());
	QObject* o = obj->findChild<QObject*>(n, Qt::FindDirectChildrenOnly);
	if (o) {
		return QObjectRef::create(o);
	}
	int pidx = metaObject()->indexOfProperty(n.toUtf8().constData());
	if (pidx >= 0) {
		PropertyRef* r = new PropertyRef;
		r->obj = const_cast<QObjectRef*>(this);
		r->obj->ref.ref();
		r->index = pidx;
		return ObjRef(r);
	}
	for (int midx=0;midx < metaObject()->methodCount();++midx) {
		if (n.toLatin1() == metaObject()->method(midx).name()) {
			return MethodRef::create(obj, midx);
		}
	}
	int midx = metaObject()->indexOfMethod(n.toUtf8().constData());
	if (midx >= 0) {
		return MethodRef::create(obj, midx);
	}
	return ErrorRef::create(QString("Ref error: no %1 in %2").arg(n).arg(displayName()));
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
		QString pn = metaObject()->method(i).name();//  QString::fromLatin1(metaObject()->normalizedSignature(metaObject()->method(i).methodSignature()));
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

QMetaProperty PropertyRef::metaProperty() const
{
	return obj->metaObject()->property(index);
}

PropertyRef::~PropertyRef()
{
	if (obj) {
		obj->detach();
	}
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
			return obj->metaObject()->property(index).read(obj->obj);
		}
		else {
			return obj->metaObject()->property(index).write(obj->obj, args.value(0));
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
	return VariantRef::create(obj->metaObject()->property(index).read(obj->obj));
}

void PropertyRef::printdoc(QIODevice *out) const
{
	TermOut o(out);
	o << obj->metaObject()->property(index).name() << " = " << obj->metaObject()->property(index).typeName();
}

void PropertyRef::dumpDot(QTextStream &out) const
{
	Super::dumpDot(out);
	if (obj) {
		obj->dumpDot(out);
		out << "  " << uniqName() << " -- " << obj->uniqName() << ";\n";
	}
}

QString PropertyRef::dumpAll() const
{
	return displayName() + '<' + obj->dumpAll() + '>';
}

void PropertyRef::binding(BindObject *bo)
{
	if (metaProperty().hasNotifySignal()) {
		QObject::connect(obj->obj, metaProperty().notifySignal(), bo, bo->notifyMethod());
	}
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
	return ErrorRef::create(QString("Ref error: %1 not found").arg(n));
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

//ObjRef ObjRef::fromProperty(QObject *o, int idx) {
//	PropertyRef* r = new PropertyRef;
//	r->obj = o;
//	r->index = idx;
//	return ObjRef(r);
//}

bool ObjRef::isError() const
{
	return value<ErrorRef>() != nullptr;
}

ObjRef ErrorRef::create(const QString &err)
{
	return ObjRef(new ErrorRef(err));
}

ObjRef QObjectRef::create(QObject *o) {
	QObjectRef* r = new QObjectRef(o);
	return ObjRef(r);
}

ObjRef MethodRef::create(QObject *o, int idx) {
	MethodRef* r = new MethodRef;
	r->obj = o;
	r->index = idx;
	return ObjRef(r);
}

ObjRef VariantRef::create(const QVariant &v)
{
	if (v.canConvert<QObject*>()) {
		return QObjectRef::create(v.value<QObject*>());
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

QVariant ErrorRef::exec(const QStringList &)
{
	return QString("Error object cannot be called");
}

ObjRef to_child(const QSize& s, const QString &n)
{
	if (n == "width") {
		return VariantRef::create(s.width());
	}
	if (n == "height") {
		return VariantRef::create(s.height());
	}
	return ErrorRef::create(QString("Ref error: %1 in QSize not defined").arg(n));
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
	return evalop(a->exec(args).toReal(), b->exec(args).toReal());
}

void BinaryOpRef::printdoc(QIODevice *out) const
{
	a->printdoc(out);
	out->write(displayName().toLatin1());
	b->printdoc(out);
}

void BinaryOpRef::dumpDot(QTextStream &out) const
{
	Super::dumpDot(out);
	if (a) {
		a->dumpDot(out);
		out << "  " << uniqName() << " -- " << a->uniqName() << ";\n";
	}
	if (b) {
		b->dumpDot(out);
		out << "  " << uniqName() << " -- " << b->uniqName() << ";\n";
	}
}

QString BinaryOpRef::dumpAll() const
{
	return "<" + a->dumpAll() + '>' + displayName() + '<' + b->dumpAll() + '>';
}

void BinaryOpRef::binding(BindObject *bo)
{
	a->binding(bo);
	b->binding(bo);
}

qreal MathOpRef::evalop(qreal a, qreal b)
{
	switch (_op.toLatin1()) {
	case '+':
		return a+b;
	case '-':
		return a-b;
	case '*':
		return a*b;
	case '/':
		return a/b;
	case '^':
		return qPow(a,b);
	}
	return 0;
}

QString MathOpRef::displayName() const
{
	return _op;
}

ObjRef MathOpRef::create(QChar op, const ObjRef &a, const ObjRef &b)
{
	auto* ref = new MathOpRef();
	ref->_op = op;
	ref->a = a;
	ref->b = b;
	return ObjRef(ref);
}

//qx::vm::ObjRef::~ObjRef()
//{
//	if (d && !d->ref.deref()) {
//		//vmDebug() << "Deleting " << d->uniqName();
//		delete d;
//	}
//}

} // namespace vm
} // namespace qx
