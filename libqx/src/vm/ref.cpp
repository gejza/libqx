#include "ref.h"
#include "context.h"
#include "../io/iostream.h"

namespace qx {
namespace vm {

AbstractRef::AbstractRef() noexcept : _ref(0)
{
}

AbstractRef::~AbstractRef()
{
	//vmDebug() << "Deleting " << uniqName();
}

void AbstractRef::detach()
{
	if (!_ref.deref()) {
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
    if (n.isEmpty() || n.value(0).isEmpty()) {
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
	io::TermOut o(out);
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

AbstractRef::MemberList AbstractRef::members() const
{
	return MemberList();
}

QStringList AbstractRef::lsm(const QString &prefix) const
{
	QList<Member> l = members();
	QStringList ret;
	for (auto it=l.begin();it != l.end();++it) {
		if (prefix.isEmpty() || it->name.startsWith(prefix)) {
			ret.append(it->name);
		}
	}
	return ret;
}

} // namespace vm
} // namespace qx
