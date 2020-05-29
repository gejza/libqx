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

class LIBQX_EXPORT ObjRef
{
public:
	enum Flag {
		HiddenFromHelp = 0x1,
		ShortOptionStyle = 0x2
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	inline AbstractRef &operator*() const { return *d; }
	inline AbstractRef *operator->() { return d; }
	inline AbstractRef *operator->() const { return d; }
	inline AbstractRef *data() const { return d; }
	inline const AbstractRef *constData() const { return d; }

	template<typename T>
	T* value() {
		return dynamic_cast<T*>(d);
	}
	template<typename T>
	const T* value() const {
		return dynamic_cast<const T*>(d);
	}
	//inline operator bool () const { return d != nullptr; }

	inline bool operator==(const ObjRef &other) const { return d == other.d; }
	inline bool operator!=(const ObjRef &other) const { return d != other.d; }
	inline bool operator==(const AbstractRef *ptr) const { return d == ptr; }
	inline bool operator!=(const AbstractRef *ptr) const { return d != ptr; }

	ObjRef() {}
	ObjRef(const AbstractRef* ref);
	~ObjRef();
	inline ObjRef(const ObjRef &o);

	inline ObjRef & operator=(const ObjRef &o);
	inline ObjRef &operator=(AbstractRef *o);
	inline ObjRef(ObjRef &&o) noexcept : d(o.d) { o.d = nullptr; }
	inline ObjRef &operator=(ObjRef &&other) noexcept;

	inline bool operator!() const { return !d; }

	inline void swap(ObjRef &other) noexcept
	{ qSwap(d, other.d); }

	enum class Type {
		Object,
		Property,
		Method,
		Error,
	};
	using BinaryOp = std::function<QVariant(const ObjRef& a, const ObjRef& b)>;

	static ObjRef fromError(const QString& err);
	static ObjRef fromObject(QObject* o);
	static ObjRef fromProperty(QObject* o, int idx);
	static ObjRef fromMethod(QObject* o, int idx);
	static ObjRef fromJsValue(const QJSValue& js);
	static ObjRef fromVariant(const QVariant& v);
	static ObjRef fromBinaryOp(BinaryOp op, const ObjRef& a, const ObjRef& b);

	//ObjRef(QObject* o, int i, Type t);
	//int index = 0;
	//Type type = Type::Object;
//	bool isValid() const {
//		return d;
//	}
	bool isError() const;
private:
	AbstractRef* d = nullptr;
};

class LIBQX_EXPORT AbstractRef : public QSharedData
{
public:
	AbstractRef();
	virtual ~AbstractRef();
	virtual ObjRef child(const QString& n) const;
	virtual ObjRef findChild(const QStringList& n) const final;
	virtual QStringList ls(const QString& prefix) const = 0;
	virtual QVariant exec(const QStringList& args) = 0;
	virtual QString displayName() const = 0;
	virtual ObjRef value() const;
	virtual void printdoc(QIODevice* out) const;
};

class ErrorRef : public AbstractRef
{
public:
	ErrorRef(const QString& err) {error = err;}
	QStringList ls(const QString&) const override {return QStringList();}
	QVariant exec(const QStringList& args) override;
	QString displayName() const override {return error;}
	QString error;
};

class QObjectRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	QObjectRef(QObject* o) {obj = o;}
	QPointer<QObject> obj;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	void printdoc(QIODevice* out) const override;

	const QMetaObject* metaObject() const;
};

class PropertyRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	QPointer<QObject> obj;
	int index = 0;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	ObjRef value() const override;
	void printdoc(QIODevice* out) const override;
};

class MethodRef : public AbstractRef
{
public:
	QPointer<QObject> obj;
	int index = 0;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

class VariantRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	QVariant val;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

class BinaryOpRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	ObjRef::BinaryOp _op;
	ObjRef a;
	ObjRef b;
	//ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	ObjRef value() const override;
	void printdoc(QIODevice* out) const override;
};

template<typename T>
class ValueRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	T val;
	ValueRef(const T& v) : val(v) {}
	//ObjRef child(const QString &n) const override;
	QStringList ls(const QString&) const override {
		return QStringList();
	}
	QVariant exec(const QStringList& args) override {
		Q_UNUSED(args)
		return QVariant::fromValue(val);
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
	QStringList ls(const QString&) const override {
		return ls_obj(obj);
//		return QStringList();
	}
	QVariant exec(const QStringList& args) override {
		Q_UNUSED(args)
		return QVariant();
	}
	QString displayName() const override;
//{
//		return QMetaType::typeName(qMetaTypeId<T*>());
//	}
};

class QObjectListRef : public AbstractRef
{
public:
	QMap<QString, ObjRef> objs;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

inline ObjRef::ObjRef(const AbstractRef *ref) {
	d = const_cast<AbstractRef*>(ref);
	if (d) d->ref.ref();
}

inline ObjRef::~ObjRef()  { if (d && !d->ref.deref()) delete d; }

inline ObjRef::ObjRef(const ObjRef &o) : d(o.d) { if (d) d->ref.ref(); }

inline ObjRef &ObjRef::operator=(const ObjRef &o) {
	if (o.d != d) {
		if (o.d)
			o.d->ref.ref();
		AbstractRef *old = d;
		d = o.d;
		if (old && !old->ref.deref())
			delete old;
	}
	return *this;
}

inline ObjRef &ObjRef::operator=(AbstractRef *o) {
	if (o != d) {
		if (o)
			o->ref.ref();
		AbstractRef *old = d;
		d = o;
		if (old && !old->ref.deref())
			delete old;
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

inline QDebug operator<<(QDebug debug, const qx::vm::ObjRef& r)
{
	QDebugStateSaver saver(debug);
	debug.nospace() << "Ref(" << r->displayName() << ")";
	return debug;
}

#define vmDebug() qCDebug(vmLog)
#define vmInfo() qCInfo(vmLog)
#define vmWarning() qCWarning(vmLog)
#define vmCritical() qCCritical(vmLog)

#endif // QX_VM_OBJREF_H
