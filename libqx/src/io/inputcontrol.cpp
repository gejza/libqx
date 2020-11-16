#include "inputcontrol.h"

namespace qx {
namespace io {

InputControl::InputControl()
{

}

void InputControl::replace(const QString &str)
{
	text = beforeCursor() + str;
	cursor = text.size();
}

bool InputControl::backspace()
{
	if (cursor > 0) {
		cursor--;
		text.remove(cursor, 1);
		return true;
	}
	return false;
}

void InputControl::moveCursor(int d)
{
	cursor += d;
	if (cursor < 0) {
		cursor = 0;
	}
	if (cursor >= text.size()) {
		cursor = text.size();
	}
}

void InputControl::input(const QString &str)
{
	text.insert(cursor, str);
	cursor+=str.size();
}

void InputControl::input(QChar c)
{
	text.insert(cursor, c);
	cursor++;
}

void InputControl::clear()
{
	text.clear();
	cursor = 0;
}

void InputControl::set(const QString &txt)
{
	text = txt;
	cursor = text.size();
}

} // namespace io
} // namespace qx
