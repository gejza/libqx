#include "objref.h"
#include "bindobject.h"
#include "context.h"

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

Q_LOGGING_CATEGORY(vmLog, "qx.vm", QtDebugMsg)

ObjRef UnaryRef::child(int index) const
{
	Q_ASSERT(index == 0);
	return _child;
}

AbstractRef::Flags QObjectRef::flags() const
{
	return Flags();
}

QVariant QObjectRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	return QVariant::fromValue(obj);
}

ObjRef QObjectRef::member(const QString &n) const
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

AbstractRef::MemberList QObjectRef::members() const
{
	MemberList ret;
	for (int i=0;i < metaObject()->propertyCount();++i) {
		QString pn = QString::fromLatin1(metaObject()->property(i).name());
		ret << Member{Member::Type::Property, pn};
	}
	for (int i=0;i < obj->metaObject()->methodCount();++i) {
		QString pn = metaObject()->method(i).name();//  QString::fromLatin1(metaObject()->normalizedSignature(metaObject()->method(i).methodSignature()));
		ret << Member{Member::Type::Method, pn};
	}
	for (QObject* ch : obj->children()) {
		if (!ch->objectName().isEmpty()) {
			ret << Member{Member::Type::Child, ch->objectName()};
		}
	}
	return ret;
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

AbstractRef::Flags PropertyRef::flags() const
{
	return metaProperty().isConstant() ? Flags(Flag::Constant) : Flags();
}

ObjRef PropertyRef::child(int index) const
{
	Q_ASSERT(index == 0);
	return ObjRef(obj.data());
}

QVariant PropertyRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	if (obj) {
		return obj->metaObject()->property(index).read(obj->obj);
	}
	return QVariant();
}

AbstractRef::MemberList PropertyRef::members() const
{
	return value()->members();
}

ObjRef PropertyRef::member(const QString &n) const
{
	return value()->member(n);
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

AbstractRef::Flags MethodRef::flags() const
{
	return Flag::Callable;
}

QVariant MethodRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	if (obj) {
		QMetaMethod m = obj->metaObject()->method(index);
		vmInfo() << "Runing method" << m.name() << "with tag" << m.tag();
		//return obj->metaObject()->method(index).methodSignature();
		QVariant rt(QMetaType::type(m.typeName()),
				static_cast<void*>(NULL));

			QGenericReturnArgument returnArgument(
				m.typeName(),
				const_cast<void*>(rt.constData())
			);

		if (childCount() == 4) {
			QVariant a1 = child(0)->eval(ctx);
			QVariant a2 = child(1)->eval(ctx);
			QVariant a3 = child(2)->eval(ctx);
			QVariant a4 = child(3)->eval(ctx);
			if (!obj->metaObject()->method(index)
				.invoke(obj, returnArgument,
						Q_ARG(QVariant, a1), Q_ARG(QVariant, a2), Q_ARG(QVariant, a3), Q_ARG(QVariant, a4))) {
				return QVariant();
			}
		}
		if (childCount() == 3) {
			QVariant a1 = child(0)->eval(ctx);
			QVariant a2 = child(1)->eval(ctx);
			QVariant a3 = child(2)->eval(ctx);
			if (!obj->metaObject()->method(index)
				.invoke(obj, returnArgument,
						Q_ARG(QVariant, a1), Q_ARG(QVariant, a2), Q_ARG(QVariant, a3))) {
				return QVariant();
			}
		}
		if (childCount() == 2) {
			QVariant a1 = child(0)->eval(ctx);
			QVariant a2 = child(1)->eval(ctx);
			if (!obj->metaObject()->method(index)
				.invoke(obj, returnArgument,
						Q_ARG(QVariant, a1), Q_ARG(QVariant, a2), Q_ARG(QVariant, a2))) {
				return QVariant();
			}
		}
		if (childCount() == 1) {
			QVariant a1 = child(0)->eval(ctx);
			if (!obj->metaObject()->method(index)
				.invoke(obj, returnArgument,
						Q_ARG(QVariant, a1))) {
				return QVariant();
			}
		}
		if (childCount() == 0) {
			QVariant a1 = child(0)->eval(ctx);
			if (!obj->metaObject()->method(index)
				.invoke(obj, returnArgument)) {
				return QVariant();
			}
		}
		return rt;
	}
	return QVariant();
}

QString MethodRef::displayName() const
{
	return obj->metaObject()->method(index).methodSignature();
}

QVariant HelpRef::eval(Context *ctx)
{
	child(0)->printdoc(ctx->cout());
	return QVariant();
}

QString HelpRef::displayName() const
{
	return QString("help(%1)").arg(child(0)->displayName());
}

QVariant NamespaceRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	return QVariant();
}

AbstractRef::MemberList NamespaceRef::members() const
{
	MemberList ret;
	for (auto it=objs.begin();it != objs.end();++it) {
		ret << Member{Member::Type::Child, it.key()};
	}
	return ret;
}

ObjRef NamespaceRef::member(const QString &n) const
{
	auto it = objs.find(n);
	if (it != objs.end()) {
		return it.value();
	}
	return ErrorRef::create(QString("Ref error: %1 not found").arg(n));
}

QString NamespaceRef::displayName() const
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

AbstractRef::Flags ErrorRef::flags() const
{
	return Flag::Constant;
}

QVariant ErrorRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	return error;
}

void CallRef::add(const ObjRef &ref)
{
	_args.append(ref);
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

QVariant VariantRef::eval(Context *ctx)
{
	Q_UNUSED(ctx);
	return val;
}

ObjRef VariantRef::member(const QString &n) const
{
	if (val.canConvert(QMetaType::QSize)) {
		return to_child(val.toSize(), n);
	}
	return Super::member(n);
}

QString VariantRef::displayName() const
{
	return QString("%1:%2").arg(val.typeName()).arg(val.toString());
}

AbstractRef::Flags BinaryOpRef::flags() const
{
	return left->isConst() && right->isConst() ? Flags(Flag::Constant) : Flags();
}

ObjRef BinaryOpRef::child(int index) const
{
	Q_ASSERT(index >= 0 && index < 2);
	return index ? right : left;
}

QVariant BinaryOpRef::eval(Context *ctx)
{
	return evalop(left->eval(ctx).toReal(), right->eval(ctx).toReal());
}

void BinaryOpRef::printdoc(QIODevice *out) const
{
	left->printdoc(out);
	out->write(displayName().toLatin1());
	right->printdoc(out);
}

QString BinaryOpRef::dumpAll() const
{
	//return "<" + left->dumpAll() + '>' + displayName() + '<' + right->dumpAll() + '>';
	Range r = fullRange();
	return QString("<%1>%2<%3>").arg(r.beg).arg(displayName()).arg(r.end);
}

void BinaryOpRef::binding(BindObject *bo)
{
	left->binding(bo);
	right->binding(bo);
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
	ref->left = a;
	ref->right = b;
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
