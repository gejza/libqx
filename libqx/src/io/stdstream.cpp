#include "stdstream.h"
#include "printutils.h"
#include "printout.h"

//#include <QElapsedTimer>
//#include <unistd.h>
//#include <iostream>
//#include <QRegularExpression>

namespace qx {
namespace io {





StdStream::StdStream(QObject *parent)
	: Super(parent)
{
	open(WriteOnly);
}

StdStream::~StdStream()
{

}

qint64 StdStream::writeData(const char *data, qint64 len)
{
	PrintOut::global().writeToOut(data, len);
	return len;
}

bool StdStream::atEnd() const
{
	//return std::cin.eof();
	return true;
}


void StdStream::logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	necrolog(this, type, context, msg);
}

void StdStream::hidePrompt()
{
	PrintOut::global().hidePrompt();
}

void StdStream::finishPrompt()
{
	PrintOut::global().finishPrompt();
}

bool StdStream::isPrompted() const
{
	return PrintOut::global().isPrompted();
}

void StdStream::writeProgress(const QString &label, int val, int max)
{
	PrintOut::global().writeProgress(label, val, max);
}

void StdStream::setColor(Qt::GlobalColor c)
{
	PrintOut::global().setColor(c);
}

void StdStream::resetColor()
{
	PrintOut::global().resetColor();
}

} // namespace io
} // namespace qx
