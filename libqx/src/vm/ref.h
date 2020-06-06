#ifndef QX_VM_REF_H
#define QX_VM_REF_H

#include "../libqx_global.h"

#include <QSharedData>

class QVariant;
class QTextStream;
class QIODevice;

namespace qx {
namespace vm {

class ObjRef;
class Context;
class BindObject;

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

class LIBQX_EXPORT AbstractRef
{
public:


	struct Member
	{
		enum class Type {
			Property,
			Method,
			Child,
		};
		Type type;
		QString name;
	};
	using MemberList = QList<Member>;

	enum class Flag {
		Constant = 1 << 0,
		Callable = 1 << 1,
		Help = 1 << 2,
		Struct = 1 << 3,
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	AbstractRef() noexcept;
	virtual ~AbstractRef();
	bool ref() noexcept {return _ref.ref();}
	void detach();
	QString uniqName() const;
	bool isConst() const {return flags().testFlag(Flag::Constant);}
	Range fullRange() const;

	virtual Flags flags() const = 0;
	virtual int childCount() const {return 0;}
	virtual ObjRef child(int index) const;

	virtual QVariant eval(Context* ctx) = 0;

	virtual MemberList members() const;
	virtual QStringList lsm(const QString&) const;

	virtual void binding(BindObject* bo);


	virtual ObjRef member(const QString& n) const;
	virtual ObjRef findMember(const QStringList& n) const final;
	//virtual QStringList ls(const QString&) const {return QStringList();}
	virtual QString displayName() const = 0;
	virtual ObjRef value() const;
	virtual void printdoc(QIODevice* out) const;

	void dumpDot(QTextStream &out) const;
	virtual QString dumpAll() const;

	Range _range;

	Q_DISABLE_COPY(AbstractRef)
protected:
	mutable QAtomicInt _ref;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(AbstractRef::Flags)


} // namespace vm
} // namespace qx

#endif // QX_VM_REF_H
