#include "console.h"
#include <QSocketNotifier>
#include <QTextStream>
#include <QDebug>

#include <unistd.h> //Provides STDIN_FILENO
#include <termios.h>
#include <iostream>
#include <QCoreApplication>

namespace qx {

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

/* Read 1 character without echo */
char getch(void)
{
	return getchar();
}

Console::Console(QObject *parent)
	: Super(parent)
{
	m_prompt = "> ";
}

Console::~Console()
{
	if (m_prompted) {
		hidePrompt();
	}
	if (m_inputNotifier) {
		resetTermios();
	}
}

void Console::grabInput()
{
	Q_ASSERT(m_inputNotifier == nullptr);
	if (!::isatty(STDIN_FILENO)) {
		return;
	}

	initTermios();
	m_inputNotifier = new QSocketNotifier(STDIN_FILENO, QSocketNotifier::Read, this);
	connect(m_inputNotifier, &QSocketNotifier::activated, this, &Console::onNotify);
	m_inputNotifier->setEnabled(true);
}

void Console::process()
{
	if (!m_inputNotifier) {
		QMetaObject::invokeMethod(QCoreApplication::instance(), "quit", Qt::QueuedConnection );
	}
	else {
		showPrompt();
	}
}

void Console::exec(const QString &cmd)
{

	setWindowTitle(m_cmd);
	out() << "Run cmd:" << m_cmd << '\n';

}

QTextStream &Console::err()
{
	static QTextStream qerr(stderr);
	return qerr;
}

QTextStream& Console::out()
{
	static QTextStream o(stdout);
	return o;
}

void Console::setWindowTitle(const QString &title)
{
	QTextStream qout(stdout);
	qout << "\x1b]0;" << title << "\x07";
}

void Console::onNotify()
{
	//qInfo() << "On notify";
	//QTextStream qerr(stderr);
	//qerr << str << '\n';
	char buff[32];
	ssize_t n = ::read(STDIN_FILENO, buff, sizeof(buff));
	Q_ASSERT(n > 0);
	if (n > 1) {
		Q_ASSERT(n == 3);
		if (buff[2] == 65) {
			moveHistory(-1);
			return;
		}
		if (buff[2] == 66) {
			moveHistory(1);
			return;
		}
		if (buff[2] == 67 || buff[2] == 68) {
			out() << QByteArray(buff, 3);
			out().flush();
			return;
		}

		hidePrompt();
		out() << "read" << (int)buff[2] << '\n';
		out().flush();
		showPrompt();
		return;
	}
	if (buff[0] == '\n') {
		runCmd();
		return;
	}
	if (buff[0] == 4) {
		hidePrompt();
		QMetaObject::invokeMethod(QCoreApplication::instance(), "quit", Qt::QueuedConnection );
		return;
	}
	addChar(buff[0]);
	return;
	//emit onCmd(cc);

	/*QByteArray d;
	while (std::cin.rdbuf()->in_avail() > 0) {
		char cc;
		std::cin.get(cc);
		d.append(cc);
	}
	*/
	/*

	while (std::cin.rdbuf()->in_avail()) {
	}*/

	//while (std::cin.eof())
	//std::cin.get()
	//char buff[256];
	//size_t ret = ::fread(buff, 1, 256, stdin);
	//QByteArray d(buff, ret);

	//QTextStream in(stdin);
	//std::cin.rdbuf()->in_avail();
	//QString d = in.readAll();
	//qInfo() << "::" << cc;
}

void Console::showPrompt()
{
	Q_ASSERT(m_prompted == false);
	out() << m_prompt << m_cmd;
	out().flush();
	m_prompted = true;
}

void Console::hidePrompt()
{
	Q_ASSERT(m_prompted == true);
	out() << "\r\033[K";
	m_prompted = false;
}

void Console::addChar(char c)
{
	m_cmd.append(QChar(c));
	if (m_prompted) {
		out() << c;
		out().flush();
	}
	//fflush(stdout);
}

void Console::runCmd()
{
	if (m_cmd.isEmpty()) {
		return;
	}
	if (m_cmd == "up") {
		out() << "\033[2A\033[K";
		out().flush();
		return;
	}
	hidePrompt();
	m_history.append(m_cmd);
	exec(m_cmd);
	m_historyPos = m_history.size();
	m_cmd.clear();
	showPrompt();
}

void Console::moveHistory(int d)
{
	int newPosition = qBound(0, m_historyPos + d, m_history.size());
	if (newPosition == m_historyPos)
		return;
	hidePrompt();
	if (newPosition < m_history.size()) {
		m_cmd = m_history.at(newPosition);
	}
	else {
		m_cmd.clear();
	}
	m_historyPos = newPosition;
	showPrompt();
}

} // namespace qx
