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

	inline AbstractRef &operator*() const { return *d; }
	inline AbstractRef *operator->() { return d; }
	inline AbstractRef *operator->() const { return d; }
	inline AbstractRef *data() const { return d; }
	inline const AbstractRef *constData() const { return d; }

	inline operator bool () const { return d != nullptr; }

	inline bool operator==(const ObjRefT &other) const { return d == other.d; }
	inline bool operator!=(const ObjRefT &other) const { return d != other.d; }
	inline bool operator==(const AbstractRef *ptr) const { return d == ptr; }
	inline bool operator!=(const AbstractRef *ptr) const { return d != ptr; }

	~ObjRefT() {
		if (d) d->detach();
	}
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

/*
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
	inline operator bool () const { return d != nullptr; }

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
	using MathOp = std::function<qreal(qreal a, qreal b)>;

	static ObjRef fromError(const QString& err);
	static ObjRef fromObject(QObject* o);
	//static ObjRef fromProperty(QObject* o, int idx);
	static ObjRef fromMethod(QObject* o, int idx);
	static ObjRef fromJsValue(const QJSValue& js);
	static ObjRef fromVariant(const QVariant& v);
	static ObjRef fromBinaryOp(BinaryOp op, const ObjRef& a, const ObjRef& b, const QString& name);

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
*/

class LIBQX_EXPORT AbstractRef : public QSharedData
{
public:
	AbstractRef();
	virtual ~AbstractRef();
	void detach();
	virtual ObjRef child(const QString& n) const;
	virtual ObjRef findChild(const QStringList& n) const final;
	virtual QStringList ls(const QString& prefix) const = 0;
	virtual QVariant exec(const QStringList& args) = 0;
	virtual QString displayName() const = 0;
	virtual ObjRef value() const;
	virtual void printdoc(QIODevice* out) const;

	virtual void dumpDot(QTextStream &out) const;
	virtual QString dumpAll() const;

	virtual QVariant eval(Context* ctx);

	virtual void binding(BindObject*) {}

	QString uniqName() const;

	int _beg_src = 0;
	int _end_src = 0;

	Q_DISABLE_COPY(AbstractRef)
};

class LIBQX_EXPORT ErrorRef : public AbstractRef
{
public:
	ErrorRef(const QString& err) {error = err;}
	QStringList ls(const QString&) const override {return QStringList();}
	QVariant exec(const QStringList& args) override;
	QString displayName() const override {return error;}
	QString error;

	static ObjRef create(const QString& err);
};

class LIBQX_EXPORT QObjectRef : public AbstractRef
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

	static ObjRef create(QObject* o);
};

class LIBQX_EXPORT PropertyRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	QMetaProperty metaProperty() const;
	//QPointer<QObject> obj;
	~PropertyRef() override;
	mutable QObjectRef* obj = nullptr;
	int index = 0;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	ObjRef value() const override;
	void printdoc(QIODevice* out) const override;
	void dumpDot(QTextStream &out) const override;
	QString dumpAll() const override;

	//QVariant eval(Context *ctx) override;
	void binding(BindObject *bo) override;
};

class LIBQX_EXPORT MethodRef : public AbstractRef
{
public:
	QPointer<QObject> obj;
	int index = 0;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;

	static ObjRef create(QObject* o, int idx);
};

class LIBQX_EXPORT VariantRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	~VariantRef() override {}
	QVariant val;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;

	static ObjRef create(const QVariant& v);
};

class LIBQX_EXPORT BinaryOpRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	ObjRef a;
	ObjRef b;
	virtual qreal evalop(qreal a, qreal b) = 0;
	//ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	//ObjRef value() const override;
	QVariant exec(const QStringList& args) override;
	void printdoc(QIODevice* out) const override;
	void dumpDot(QTextStream &out) const override;
	QString dumpAll() const override;

	void binding(BindObject *bo) override;
};

class LIBQX_EXPORT MathOpRef : public BinaryOpRef
{
	using Super = BinaryOpRef;
public:
	QChar _op;
	qreal evalop(qreal a, qreal b) override;
	//ObjRef child(const QString &n) const override;
	//QStringList ls(const QString& prefix) const override;
	//QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	//ObjRef value() const override;
	//void printdoc(QIODevice* out) const override;

	static ObjRef create(QChar op, const ObjRef &a, const ObjRef &b);
};

/*
class LIBQX_EXPORT BinaryFncOpRef : public BinaryOpRef
{
	using Super = BinaryOpRef;
public:
	QString _name;
	ObjRef::MathOp _op;
	qreal evalop(qreal a, qreal b) override {return _op(a,b);}
	//ObjRef child(const QString &n) const override;
	//QStringList ls(const QString& prefix) const override;
	QString displayName() const override {return _name;}
	//ObjRef value() const override;
	//void printdoc(QIODevice* out) const override;

	static ObjRef create(ObjRef::Math op, const ObjRef &a, const ObjRef &b, const QString &name);
};
*/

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

inline ObjRef::ObjRef(const ObjRef &o) { d = o.d; if (d) d->ref.ref(); }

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
	if (r->_beg_src != r->_end_src) {
		debug.nospace() << "[" << r->_beg_src << ";" << r->_end_src << "]";
	}
	return debug;
}

#define vmDebug() qCDebug(vmLog)
#define vmInfo() qCInfo(vmLog)
#define vmWarning() qCWarning(vmLog)
#define vmCritical() qCCritical(vmLog)

#endif // QX_VM_OBJREF_H
