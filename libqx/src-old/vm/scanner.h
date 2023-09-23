#ifndef QX_VM_SCANNER_H
#define QX_VM_SCANNER_H

#include "def.h"

namespace qx {
namespace vm {

class LIBQX_EXPORT Scanner
{
public:
	enum class Mode {
		Basic,
		JavaScript,
		String,
	};
	Scanner& operator=(const QString& str);
	//Scanner& operator++() {shift(); return *this;}
	//Scanner operator++(int) {auto ret = *this; ++(*this); return ret;}
	Type operator++() {return shift();}
	Type operator++(int) {Type r = type(); ++(*this); return r;}
	bool operator==(Type t) const {return t == _type;}
	bool operator!=(Type t) const {return t != _type;}

	void setMode(Mode m);

	Type shift();
	Type type() const {return _type;}
	QString str() const;
	Range range() const {return Range{_pos, _end};}
	QString remainStr() const {return _src.mid(_pos);}
	bool atEnd() const {return _pos >= _src.size();}

	ObjRef getValue() const;

	bool _incomplete = false;
	bool _skipws = false;
protected:
	Type scan();
	inline const QChar at(int i) const {return i < _src.size() ? _src.at(i):QChar();}
	bool isNext(const char* str, int p) const;
private:
	QString _src;
	int _pos = 0;
	int _end = 0;
	Mode _m = Mode::Basic;
	Type _type = Type::Unknown;
};

} // namespace vm
} // namespace qx

QDebug LIBQX_EXPORT operator<<(QDebug debug, const qx::vm::Scanner &sc);

#endif // QX_VM_SCANNER_H
