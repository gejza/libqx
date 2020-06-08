#include "scanner.h"

#include <QLoggingCategory>

namespace qx {
namespace vm {

Scanner &Scanner::operator=(const QString &str)
{
	_src = str;
	_pos = _end = 0;
	_type = Type::Unknown;
	if (str.isEmpty()) {
		_type = _incomplete ? Type::Unfinished : Type::End;
	}
	return *this;
}

void Scanner::setMode(Scanner::Mode m)
{
	_m = m;
	//_end = _pos;
	//_type = scan();
}

Type Scanner::shift()
{
	if (atEnd()) {
		return type();
	}
	_pos = _end;
	_type = scan();
	while (_type == Type::WhiteSpace && _skipws) {
		_pos = _end;
		_type = scan();
	}
	if (_type == Type::Name && _incomplete && at(_end).isNull()) {
		_type = Type::Unfinished;
	}
	vmDebug() << "Lookahead" << _type;
	return _type;
}

QString Scanner::str() const
{
	if (_type == Type::String && _src.at(_pos) == '\'') {
		return _src.mid(_pos+1, _end-_pos-2);
	}
	return _src.mid(_pos, _end-_pos);
}

ObjRef Scanner::getValue() const
{
	if (type() == Type::Number) {
		ObjRef oo = new ValueRef<int>(str().toInt());
		//ObjRef oo = VariantRef::create(str().toInt());
		oo->_range = range();
		return oo;
	}
	Q_ASSERT(type() == Type::String);
	ObjRef oo = new ValueRef<QString>(str());
	//ObjRef oo = VariantRef::create(str().toInt());
	oo->_range = range();
	return oo;
}

Type Scanner::scan()
{
	if (atEnd()) {
		return _incomplete ? Type::Unfinished : Type::End;
	}
	if (_m == Mode::JavaScript) {
		int p = _end;
		while (!at(p).isNull() && !isNext("}}", p) && !isNext("{%", p) && (p-_end) < 4) {
			p++;
		}
		if (p != _end) {
			_end = p;
			return _type = Type::String;
		}
		if (isNext("}}", p)) {
			_end += 2;
			return _type = Type::ScriptEnd;
		}
		if (isNext("{%", p)) {
			_end += 2;
			return _type = Type::BasicBegin;
		}
		Q_ASSERT(!"unreached");
	}
	if (at(_end).isSpace()) {
		while (at(_end).isSpace()) {
			_end++;
		}
		return Type::WhiteSpace;
	}
	if (isNext("{{", _end)) {
		_end += 2;
		return Type::ScriptBegin;
	}
	if (isNext("%}", _end)) {
		_end += 2;
		return Type::BasicEnd;
	}
	if (isNext("(", _end)) {
		_end++;
		return Type::BeginParences;
	}
	if (isNext(")", _end)) {
		_end++;
		return Type::EndParences;
	}
	if (isNext(".", _end)) {
		_end++;
		return Type::Dot;
	}
	if (isNext(",", _end)) {
		_end++;
		return Type::Comma;
	}
	if (isNext("?", _end)) {
		_end++;
		return Type::HelpMark;
	}
	if (isNext("'", _end)) {
		_end++;
		while (at(_end) != '\'') {
			_end++;
		}
		_end++;
		return Type::String;
	}
	if (QString("+-*/^.").indexOf(at(_end)) >= 0) {
		_end++;
		return Type::Operator;
	}
	if (at(_end).isDigit()) {
		while (_end < _src.size() && at(_end).isNumber()) {
			_end++;
		}
		return Type::Number;
	}
	while (_end < _src.size() && (at(_end) == '_' || at(_end).isLetterOrNumber())) {
		_end++;
	}
	if (_pos != _end) {
		return Type::Name;
	}
	vmFatal("Unknown char %c", at(_pos).toLatin1());
	_end++;
	return Type::Unknown;
}

bool Scanner::isNext(const char *str, int p) const
{
	while (*str && p < _src.size()) {
		if (at(p) != *str) {
			return false;
		}
		str++;
		p++;
	}
	return *str == 0;
}


} // namespace vm
} // namespace qx

QDebug operator<<(QDebug debug, const qx::vm::Scanner &sc)
{
	QDebugStateSaver saver(debug);
	debug.nospace() << sc.type() << '(' << sc.str() << ')';
	return debug;
}
