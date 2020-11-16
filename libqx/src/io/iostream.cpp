#include "iostream.h"

#include <QDebug>

namespace qx {
namespace io {

IOStream::IOStream(QObject *parent)
	: Super(parent)
{

}

bool IOStream::open(QIODevice::OpenMode flags)
{
	return QIODevice::open(flags | QIODevice::Unbuffered);
}

void IOStream::printEscaped(const char *c, size_t n)
{
	putChar('<');
	while (n > 0) {
		if (QChar::isPrint(*c)) {
			putChar(*c);
		}
		else {
			write(QString("\\%1").arg(*c).toLatin1());
		}
		c++; n--;
	}
	putchar('>');
}

qint64 IOStream::readData(char *data, qint64 maxlen)
{
	Q_UNUSED(data)
	Q_UNUSED(maxlen);
	qWarning() << "Cannot read from IOStream";
	return 0;
}

TermOut::TermOut(QIODevice *dev)
	: Super(dev)
{
	auto* s = qobject_cast<IOStream*>(device());
	if (s) {
		//s->resetColor();
	}
}

TermOut::~TermOut()
{
	auto* s = qobject_cast<IOStream*>(device());
	if (s) {
		flush();
		//s->resetColor();
	}
}

TermOut &TermOut::esc(char c, int n)
{
	*this << "\033[";
	if (n != -1) {
		*this << QString::number(n);
	}
	*this << c;
	return *this;
}

TermOut &operator<<(TermOut &out, Qt::GlobalColor c)
{
	auto* s = qobject_cast<IOStream*>(out.device());
	if (s) {
		out.flush();
		//s->setColor(c);
	}
	return out;
}

} // namespace io
} // namespace qx
