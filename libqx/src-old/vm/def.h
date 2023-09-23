#ifndef QX_VM_DEF_H
#define QX_VM_DEF_H

#include <Qt>
#include "objref.h"

namespace qx {
namespace vm {
#if QT_VERSION >= 0x051400
Q_NAMESPACE_EXPORT(LIBQX_EXPORT)
#else
LIBQX_EXPORT
Q_NAMESPACE
#endif

class Context;

struct OpCaps
{
	enum class Asoc {
		Left,
		Right,
		Begin,
		End,
		None,
	};
	OpCaps(QChar c, Asoc a, int p = 0) {
		_c = c;
		_asoc = a;
		_prec = p;
	}
	QChar _c;
	Asoc _asoc = Asoc::None;
	int _prec = 0;

	bool isLess(const OpCaps& o) const {
		if (o._asoc == Asoc::Begin) {
			return false;
		}
		if (_asoc == Asoc::Left) {
			return _prec <= o._prec;
		}
		if (_asoc == Asoc::Right) {
			return _prec < o._prec;
		}
		return true;
	}
	using OpDef = QList<OpCaps>::const_iterator;
};

struct Op
{
	OpCaps::OpDef _c;
	Range range;
	//TODO prejmenovat
	bool isLess(const Op& o) const {
		return _c->isLess(*o._c);
	}
	bool operator==(QChar c) const {
		return _c->_c == c;
	}
	bool operator!=(QChar c) const {
		return _c->_c != c;
	}
	QString str() const {
		return QString("%1[%2,%3]").arg(_c->_c).arg(range.beg).arg(range.end);
	}
};

enum class Type {
	End,
	Unfinished,
	WhiteSpace,
	Name,
	String,
	Number,
	Operator,
	Comma,
	Dot,
	HelpMark,
	BeginParences,
	EndParences,
	ScriptBegin,
	ScriptEnd,
	BasicBegin,
	BasicEnd,
	Unknown,
};

Q_ENUM_NS(Type)

} // namespace vm
} // namespace qx

#endif // QX_VM_DEF_H
