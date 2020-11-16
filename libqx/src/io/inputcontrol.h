#ifndef QX_IO_INPUTCONTROL_H
#define QX_IO_INPUTCONTROL_H

#include <QString>

namespace qx {
namespace io {

class InputControl
{
public:
	InputControl();

	QString text;
	int cursor = 0;
	//int m_cursorPos = 0;

	QString beforeCursor() const { return text.left(cursor); }
	void replace(const QString& str);

	bool backspace();

	void moveCursor(int d);

	void input(const QString& str);
	void input(QChar c);

	bool isEmpty() const {return text.isEmpty();}

	void clear();

	void set(const QString& txt);
};

} // namespace io
} // namespace qx

#endif // QX_IO_INPUTCONTROL_H
