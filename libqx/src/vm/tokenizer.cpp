#include "tokenizer.h"
#include "objref.h"

#include <QLoggingCategory>


namespace qx {
namespace vm {

Tokenizer::Tokenizer()
{
	//_str = str;
	_pos = 0;
	_end = 0;
	_ops['?'] = Type::Help;
	_ops['.'] = Type::Dot;
}

bool Tokenizer::next()
{
	_pos = _end;
	while (_skip_ws && _pos < _str.size() && _str.at(_pos).isSpace()) {
		_pos++;
	}
	if (_pos >= _str.size()) {
		return false;
	}
	if (_ops.contains(_str.at(_pos).toLatin1())) {
		_type = _ops.value(_str.at(_pos).toLatin1());
		_end = _pos + 1;
		return true;
	}
	_end = _pos;
	while (_end < _str.size() && (_str.at(_end) == '_' || _str.at(_end).isLetterOrNumber())) {
		_end++;
	}
	if (_end == _pos) {
		vmWarning() << "Cannot parse" << remainStr();
		return false;
	}
	_type = Type::Name;
	return !is_incomplete || _end < _str.size();
}

QString Tokenizer::str() const
{
	return _str.mid(_pos, _end-_pos);
}

QString Tokenizer::remainStr() const
{
	return _str.mid(_pos);
}

} // namespace vm
} // namespace qx
