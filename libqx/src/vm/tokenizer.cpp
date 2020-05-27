#include "tokenizer.h"

namespace qx {
namespace vm {

Tokenizer::Tokenizer(const QString &str)
{
	_str = str;
	_pos = 0;
	_end = 0;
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
	if (_str.at(_pos) == '.') {
		_type = Type::Dot;
		_end = _pos + 1;
		return true;
	}
	_end = _pos;
	while (_end < _str.size() && _str.at(_end).isLetterOrNumber()) {
		_end++;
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
