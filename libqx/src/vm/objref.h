#ifndef QX_VM_OBJREF_H
#define QX_VM_OBJREF_H

#include "../libqx_global.h"
#include <QDebug>
#include <QMap>
#include <QPointer>
#include <QSharedData>

class QObject;
class QJSValue;
class QVariant;

namespace qx {
namespace vm {

class AbstractRef;
class Context;

class ObjRef;
class BindObject;

template<typename T>
class LIBQX_EXPORT ObjRefT
{
public:
	enum Flag {
		HiddenFromHelp = 0x1,
		ShortOptionStyle = 0x2
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	inline T &operator*() const { return *data(); }
	inline T *operator->() { return data(); }
	inline T *operator->() const { return data(); }
	inline T *data() const { Q_CHECK_PTR(d); return d; }
	inline const T *constData() const { Q_CHECK_PTR(d); return d; }

	inline operator bool () const { return d != nullptr; }

	inline bool operator==(const ObjRefT &other) const { return d == other.d; }
	inline bool operator!=(const ObjRefT &other) const { return d != other.d; }
	inline bool operator==(const T *ptr) const { return d == ptr; }
	inline bool operator!=(const T *ptr) const { return d != ptr; }

	~ObjRefT() {
		if (d) d->detach();
	}

	ObjRefT &operator=(T *o);
	/*
	ObjRefT() {}
	ObjRefT(const AbstractRef* ref);
	template<typename Ref>
	ObjRefT(const Ref &o);
	*/

	inline bool operator!() const { return !d; }

	inline void swap(ObjRefT &other) noexcept
	{ qSwap(d, other.d); }

	enum class Type {
		Object,
		Property,
		Method,
		Error,
	};

	//ObjRef(QObject* o, int i, Type t);
	//int index = 0;
	//Type type = Type::Object;
//	bool isValid() const {
//		return d;
//	}
	bool isError() const;
protected:
	T* d = nullptr;
};

class LIBQX_EXPORT ObjRef : public ObjRefT<AbstractRef>
{
public:
	ObjRef() {}
	ObjRef(const AbstractRef* ref);
	inline ObjRef(const ObjRef &o);

	using BinaryOp = std::function<QVariant(qreal a, qreal b)>;
	using MathOp = std::function<qreal(qreal a, qreal b)>;

	inline ObjRef & operator=(const ObjRef &o);
	inline ObjRef &operator=(AbstractRef *o);
	inline ObjRef(ObjRef &&o) noexcept { d = o.d; o.d = nullptr; }
	inline ObjRef &operator=(ObjRef &&other) noexcept;

	template<typename T>
	T* value() {
		return dynamic_cast<T*>(d);
	}
	template<typename T>
	const T* value() const {
		return dynamic_cast<const T*>(d);
	}
	bool isError() const;
};

//TODO: presunout
struct Range
{
	int beg = 0;
	int end = 0;
	bool isEmpty() const {return beg == end;}
	int size() const {return end - beg;}
	Range& operator|=(const Range& o) {
		beg = qMin(beg, o.beg);
		end = qMax(end, o.end);
		return *this;
	}
};

class LIBQX_EXPORT AbstractRef : public QSharedData
{
public:
	enum class Flag {
		Constant = 1,
		Callable = 2,
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	AbstractRef();
	virtual ~AbstractRef();
	void detach();
	QString uniqName() const;
	bool isConst() const {return flags().testFlag(Flag::Constant);}
	Range fullRange() const;

	virtual Flags flags() const = 0;
	virtual int childCount() const {return 0;}
	virtual ObjRef child(int index) const;

	virtual QVariant eval(Context* ctx) = 0;

	virtual void binding(BindObject* bo);

	virtual ObjRef member(const QString& n) const;
	virtual ObjRef findMember(const QStringList& n) const final;
	virtual QStringList ls(const QString&) const {return QStringList();}
	virtual QString displayName() const = 0;
	virtual ObjRef value() const;
	virtual void printdoc(QIODevice* out) const;

	void dumpDot(QTextStream &out) const;
	virtual QString dumpAll() const;

	Range _range;

	Q_DISABLE_COPY(AbstractRef)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(AbstractRef::Flags)

class LIBQX_EXPORT ErrorRef : public AbstractRef
{
public:
	ErrorRef(const QString& err) {error = err;}
	Flags flags() const override;
	QVariant eval(Context *ctx) override;

	QStringList ls(const QString&) const override {return QStringList();}
	QString displayName() const override {return error;}
	QString error;

	static ObjRef create(const QString& err);
};

class LIBQX_EXPORT CallRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	Flags flags() const override {return Flags(Flag::Callable);}
	int childCount() const override {return _args.size();}
	ObjRef child(int index) const override {return _args.at(index);}
	void add(const ObjRef& ref);
protected:
	QVector<ObjRef> _args;
};

class LIBQX_EXPORT QObjectRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	QObjectRef(QObject* o) {obj = o;}
	Flags flags() const override;
	QVariant eval(Context *ctx) override;

	QPointer<QObject> obj;
	ObjRef member(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QString displayName() const override;
	void printdoc(QIODevice* out) const override;

	const QMetaObject* metaObject() const;

	static ObjRef create(QObject* o);
};

class LIBQX_EXPORT PropertyRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	QMetaProperty metaProperty() const;
	//QPointer<QObject> obj;
	~PropertyRef() override = default;

	Flags flags() const override;
	int childCount() const override {return 1;}
	ObjRef child(int index) const override;
	QVariant eval(Context *ctx) override;

	ObjRefT<QObjectRef> obj;
	//mutable QObjectRef* obj = nullptr;
	int index = 0;
	ObjRef member(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QString displayName() const override;
	ObjRef value() const override;
	void printdoc(QIODevice* out) const override;
	QString dumpAll() const override;

	//QVariant eval(Context *ctx) override;
	void binding(BindObject *bo) override;
};

class LIBQX_EXPORT MethodRef : public CallRef
{
public:
	Flags flags() const override;
	QVariant eval(Context *ctx) override;

	QPointer<QObject> obj;
	int index = 0;
	QStringList ls(const QString& prefix) const override;
	QString displayName() const override;

	static ObjRef create(QObject* o, int idx);
};

class LIBQX_EXPORT VariantRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	Flags flags() const override {return Flag::Constant;}
	QVariant eval(Context *ctx) override;

	QVariant val;
	ObjRef member(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QString displayName() const override;

	static ObjRef create(const QVariant& v);
};

class LIBQX_EXPORT BinaryOpRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	Flags flags() const override;
	int childCount() const override {return 2;}
	ObjRef child(int index) const override;
	QVariant eval(Context *ctx) override;

	ObjRef left;
	ObjRef right;
	virtual qreal evalop(qreal left, qreal right) = 0;
	//ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	//ObjRef value() const override;
	void printdoc(QIODevice* out) const override;
	QString dumpAll() const override;

	void binding(BindObject *bo) override;
};

class LIBQX_EXPORT MathOpRef : public BinaryOpRef
{
	using Super = BinaryOpRef;
public:
	QChar _op;
	qreal evalop(qreal left, qreal right) override;
	//ObjRef child(const QString &n) const override;
	//QStringList ls(const QString& prefix) const override;
	//QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	//ObjRef value() const override;
	//void printdoc(QIODevice* out) const override;

	static ObjRef create(QChar op, const ObjRef &left, const ObjRef &right);
};

template<typename T>
class ValueRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	ValueRef(const T& v) : val(v) {}
	Flags flags() const override {return Flag::Constant;}
	QVariant eval(Context *ctx) override {
		Q_UNUSED(ctx)
		return QVariant::fromValue(val);
	}

	T val;

	//ObjRef child(const QString &n) const override;
	QStringList ls(const QString&) const override {
		return QStringList();
	}
	QString displayName() const override {
		return QMetaType::typeName(qMetaTypeId<T>());
	}
};

template<typename T>
class ObjectRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	const T* obj = nullptr;
	static QStringList ls_obj(const T* v);

	ObjectRef(const T* v) : obj(v) {}
	//ObjRef child(const QString &n) const override;
	QVariant eval(Context *ctx) override {
		Q_UNUSED(ctx)
		return QVariant();
	}
	QStringList ls(const QString&) const override {
		return ls_obj(obj);
//		return QStringList();
	}

	QString displayName() const override;
//{
//		return QMetaType::typeName(qMetaTypeId<T*>());
//	}
};

class LIBQX_EXPORT NamespaceRef : public AbstractRef
{
public:
	Flags flags() const override {return Flags();}
	QVariant eval(Context *ctx) override;

	QMap<QString, ObjRef> objs;
	ObjRef member(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QString displayName() const override;
};

template<typename T>
ObjRefT<T> &ObjRefT<T>::operator=(T *o) {
	if (o != d) {
		if (o) o->ref.ref();
		std::swap(o, d);
		if (o) o->detach();
	}
	return *this;
}

inline ObjRef::ObjRef(const AbstractRef *ref) {
	d = const_cast<AbstractRef*>(ref);
	if (d) d->ref.ref();
}

inline ObjRef::ObjRef(const ObjRef &o) { d = o.d; if (d) d->ref.ref(); }

inline ObjRef &ObjRef::operator=(const ObjRef &o) {
	if (o.d != d) {
		if (o.d)
			o.d->ref.ref();
		AbstractRef *old = d;
		d = o.d;
		if (old) {
			old->detach();
		}
	}
	return *this;
}

inline ObjRef &ObjRef::operator=(AbstractRef *o) {
	if (o != d) {
		if (o) o->ref.ref();
		std::swap(o, d);
		if (o) o->detach();
	}
	return *this;
}

inline ObjRef &ObjRef::operator=(ObjRef &&other) noexcept
{
	ObjRef moved(std::move(other));
	swap(moved);
	return *this;
}


const QLoggingCategory &vmLog();

} // namespace vm
} // namespace qx

inline QDebug operator<<(QDebug debug, const qx::vm::Range& r)
{
	QDebugStateSaver saver(debug);
	debug.nospace() << "[" << r.beg << ";" << r.end << "]";
	return debug;
}

inline QDebug operator<<(QDebug debug, const qx::vm::ObjRef& r)
{
	QDebugStateSaver saver(debug);
	debug.nospace() << "Ref(" << r->displayName() << ")";
	if (r->_range.isEmpty()) {
		debug.nospace() << r->_range;
	}
	return debug;
}

#define vmDebug() qCDebug(vmLog)
#define vmInfo() qCInfo(vmLog)
#define vmWarning() qCWarning(vmLog)
#define vmCritical() qCCritical(vmLog)
#define vmFunc() vmDebug() << ">>>> ENTER FN" << Q_FUNC_INFO

#endif // QX_VM_OBJREF_H
