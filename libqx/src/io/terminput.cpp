#include "terminput.h"

#include <QSocketNotifier>
#include <QDebug>

#include <unistd.h> //Provides STDIN_FILENO
#ifdef Q_OS_UNIX
#include <termios.h>
#endif

namespace qx {
namespace io {
namespace {

#ifdef Q_OS_UNIX
static struct termios saved_attributes;

/* Restore old terminal i/o settings */
void resetTermios()
{
	tcsetattr(STDIN_FILENO, TCSANOW, &saved_attributes);
}

/* Initialize new terminal i/o settings */
void initTermios()
{
	tcgetattr(STDIN_FILENO, &saved_attributes); /* grab old terminal i/o settings */
	atexit(resetTermios);

	struct termios tattr;
	tattr = saved_attributes; /* make new settings same as old settings */
	//tattr.c_lflag &= ~ICANON; /* disable buffered i/o */
	//tattr.c_lflag &= echo ? ECHO : ~ECHO; /* set echo mode */
	//tcsetattr(0, TCSANOW, &newSettings); /* use these new terminal i/o settings now */
	tattr.c_lflag &= ~(ICANON|ECHO); /* Clear ICANON and ECHO. */
	tattr.c_cc[VMIN] = 1;
	tattr.c_cc[VTIME] = 0;
	tcsetattr (STDIN_FILENO, TCSAFLUSH, &tattr);
}
#else
void resetTermios() {}
void initTermios() {}
#endif
}

TermInput::TermInput(QObject *parent)
	: QIODevice(parent)
{
	grabInput();
}

TermInput::~TermInput()
{
	if (m_inputNotifier) {
		resetTermios();
	}
}

void TermInput::grabInput()
{
	Q_ASSERT(m_inputNotifier == nullptr);
	if (!::isatty(STDIN_FILENO)) {
		return;
	}

	initTermios();
	m_inputNotifier = new QSocketNotifier(STDIN_FILENO, QSocketNotifier::Read, this);
	connect(m_inputNotifier, &QSocketNotifier::activated, this, &TermInput::onNotify);
	m_inputNotifier->setEnabled(true);
	setOpenMode(QIODevice::ReadOnly | QIODevice::Unbuffered);
}

bool TermInput::open(QIODevice::OpenMode flags)
{
	Q_ASSERT((flags & QIODevice::WriteOnly) == 0);
	return Super::open(flags | QIODevice::Unbuffered);
}

void TermInput::close()
{
	Super::close();
}

qint64 TermInput::bytesAvailable() const
{
	qint64 a = Super::bytesAvailable();
	a += m_buff.size();
	return a;
}

bool TermInput::canReadLine() const
{
	return m_buff.contains('\n') || Super::canReadLine();
}

qint64 TermInput::readData(char *data, qint64 maxlen)
{
	if (maxlen > m_buff.size()) {
		maxlen = m_buff.size();
	}
	if (maxlen > 0) {
		::memcpy(data, m_buff.data(), maxlen);
		m_buff.remove(0, maxlen);
	}
	return maxlen;
}

qint64 TermInput::writeData(const char *data, qint64 len)
{
	Q_UNUSED(data);
	Q_UNUSED(len);
	return -1;
}

void TermInput::onNotify()
{
	char buff[32];
	ssize_t n = ::read(STDIN_FILENO, buff, sizeof(buff));
	if (n < 0) {
		//TODO
		qWarning() << "Cannot read from stdin";
		setErrorString("read error");
	}
	if (n > 0) {
		m_buff.append(buff, n);
		emit readyRead();
		emit channelReadyRead(STDIN_FILENO);
		while (--n >= 0) {
			if (buff[n] == 4) {
				qInfo() << "finished";
				emit readChannelFinished();
			}
		}
	}
}

} // namespace io
} // namespace qx
