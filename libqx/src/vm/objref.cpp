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

Q_LOGGING_CATEGORY(vmLog, "qx.vm", QtDebugMsg)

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

ObjRef AbstractRef::member(const QString &n) const
{
	return ErrorRef::create(QString("Ref error: %2 in %1 not defined").arg(displayName()).arg(n));
}

ObjRef AbstractRef::findMember(const QStringList &n) const
{
	if (n.isEmpty()) {
		return ObjRef(this);
	}
	return member(n.value(0))->findMember(n.mid(1));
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
	out << " " << uniqName() << " [label=\"" << displayName() << "\"];\n";
	for (int i=0;i < childCount();i++) {
		child(i)->dumpDot(out);
		out << "  " << uniqName() << " -- " << child(i)->uniqName() << ";\n";
	}
}

QString AbstractRef::dumpAll() const
{
	return displayName();
}

void AbstractRef::binding(BindObject *bo)
{
	for (int i=0;i < childCount();++i) {
		child(i)->binding(bo);
	}
}

QString AbstractRef::uniqName() const
{
	if (!_range.isEmpty()) {
		return QString("T_%1_%2").arg(_range.beg).arg(_range.end);
	}
	return QString("R%1").arg((qintptr)this);
}

Range AbstractRef::fullRange() const
{
	Range ret = _range;
	for (int i=0;i < childCount();++i) {
		ret |= child(i)->fullRange();
	}
	return ret;
}

ObjRef AbstractRef::child(int index) const
{
	Q_UNUSED(index);
	Q_ASSERT(!"no child");
	return ObjRef();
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

ObjRef PropertyRef::member(const QString &n) const
{
	return value()->member(n);
}

QStringList PropertyRef::ls(const QString &prefix) const
{
	return value()->ls(prefix);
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

QStringList MethodRef::ls(const QString &prefix) const
{
	Q_UNUSED(prefix)
	return QStringList();
}

QString MethodRef::displayName() const
{
	return obj->metaObject()->method(index).methodSignature();
}

QVariant NamespaceRef::eval(Context *ctx)
{
	Q_UNUSED(ctx)
	return QVariant();
}

ObjRef NamespaceRef::member(const QString &n) const
{
	auto it = objs.find(n);
	if (it != objs.end()) {
		return it.value();
	}
	return ErrorRef::create(QString("Ref error: %1 not found").arg(n));
}

QStringList NamespaceRef::ls(const QString &prefix) const
{
	QStringList ret;
	for (auto it=objs.begin();it != objs.end();++it) {
		if (prefix.isEmpty() || it.key().startsWith(prefix)) {
			ret << it.key();
		}
	}
	return ret;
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

QStringList VariantRef::ls(const QString &prefix) const
{
	QStringList ret;
	if (val.canConvert(QMetaType::QSize)) {
		return filter(to_ls(val.toSize()), prefix);
	}
	return ret;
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

QStringList BinaryOpRef::ls(const QString &) const
{
	return {};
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
