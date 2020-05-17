#ifndef QX_OBJREF_H
#define QX_OBJREF_H

#include <QMap>
#include <QPointer>
#include <QSharedData>
class QVariant;
class QObject;
class QJSValue;

namespace qx {

class QDataRef;

class ObjRef
{
public:
	enum Flag {
		HiddenFromHelp = 0x1,
		ShortOptionStyle = 0x2
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	inline QDataRef &operator*() const { return *d; }
	inline QDataRef *operator->() { return d; }
	inline QDataRef *operator->() const { return d; }
	inline QDataRef *data() const { return d; }
	inline const QDataRef *constData() const { return d; }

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
	inline bool operator==(const QDataRef *ptr) const { return d == ptr; }
	inline bool operator!=(const QDataRef *ptr) const { return d != ptr; }

	ObjRef(const QDataRef* ref);
	~ObjRef();
	inline ObjRef(const ObjRef &o);

	inline ObjRef & operator=(const ObjRef &o);
	inline ObjRef &operator=(QDataRef *o);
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
	static ObjRef fromError(const QString& err);
	static ObjRef fromObject(QObject* o);
	static ObjRef fromProperty(QObject* o, int idx);
	static ObjRef fromMethod(QObject* o, int idx);
	static ObjRef fromJsValue(const QJSValue& js);
	//ObjRef(QObject* o, int i, Type t);
	//int index = 0;
	//Type type = Type::Object;
//	bool isValid() const {
//		return d;
//	}
	bool isError() const;
private:
	QDataRef* d = nullptr;
};

class CmdObj
{
public:
	QString name;
	QObject* obj = nullptr;
};

class QDataRef : public QSharedData
{
public:
	QDataRef();
	virtual ~QDataRef();
	virtual ObjRef findChild(const QStringList& n) const;
	virtual QStringList ls(const QString& prefix) const = 0;
	virtual QVariant exec(const QStringList& args) = 0;
	virtual QString displayName() const = 0;
};

class QErrorRef : public QDataRef
{
public:
	QErrorRef(const QString& err) {error = err;}
	QStringList ls(const QString&) const override {return QStringList();}
	QVariant exec(const QStringList& args) override;
	QString displayName() const override {return error;}
	QString error;
};

class QObjectRef : public QDataRef
{
public:
	QObjectRef(QObject* o) {obj = o;}
	QPointer<QObject> obj;
	ObjRef findChild(const QStringList& n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;

	static QString objectName(QObject* obj);
};

class QPropertyRef : public QDataRef
{
public:
	QPointer<QObject> obj;
	int index = 0;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

class QMethodRef : public QDataRef
{
public:
	QPointer<QObject> obj;
	int index = 0;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

class QObjectListRef : public QDataRef
{
public:
	QMap<QString, ObjRef> objs;
	ObjRef findChild(const QStringList& n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
};

inline ObjRef::ObjRef(const QDataRef *ref) {
	d = const_cast<QDataRef*>(ref);
	if (d) d->ref.ref();
}

inline ObjRef::~ObjRef()  { if (d && !d->ref.deref()) delete d; }

inline ObjRef::ObjRef(const ObjRef &o) : d(o.d) { if (d) d->ref.ref(); }

inline ObjRef &ObjRef::operator=(const ObjRef &o) {
	if (o.d != d) {
		if (o.d)
			o.d->ref.ref();
		QDataRef *old = d;
		d = o.d;
		if (old && !old->ref.deref())
			delete old;
	}
	return *this;
}

inline ObjRef &ObjRef::operator=(QDataRef *o) {
	if (o != d) {
		if (o)
			o->ref.ref();
		QDataRef *old = d;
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

} // namespace qx

#endif // QX_OBJREF_H
