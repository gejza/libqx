#include "console.h"
#include "vm/env.h"
#include "vm/context.h"
#include "vm/tokenizer.h"

#include <QSocketNotifier>
#include <QTextStream>
#include <QDebug>

#include <unistd.h> //Provides STDIN_FILENO
#include <termios.h>
#include <iostream>
#include <QCoreApplication>
#include <QFile>
#include <QElapsedTimer>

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

TermOut::TermOut(FILE *fileHandle)
	: Super(fileHandle)
{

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

//template<typename ...Ts>
//Cmd::ExecFunc exc_f(std::function<int(Ts...)>& fnc)
//{
//	return [fnc](const QStringList&) -> int {
//		return fnc();
//	};
//}

int numsame(const QString& s1, const QString& s2, int max = 100) {
	int i=0;
	while (i < max && i < s1.size() && i < s2.size()) {
		if (s1.at(i) != s2.at(i)) {
			return i;
		}
		i++;
	}
	return i;
}

QString sharedprefix(const QStringList& sl)
{
	QString p = sl.value(0);
	for (int i=1;i < sl.count() && !p.isEmpty();++i) {
		int pi = numsame(p, sl.value(i));
		p.resize(pi);
	}
	return p;
}

//Cmd::Cmd(const QString &name)
//{
//	this->name = name;
//}

Console* __con = nullptr;

Console::Console(QObject *parent)
	: Super(parent)
{
	__con = this;
	m_prompt = "> ";

	vm::Env::instance()->addCmdV<void>("help", std::bind(&Console::showHelp, this))
			->setDescription(tr("Show help"));

	auto* title_cmd = new vm::Command("title");
	title_cmd->setDescription(tr("Set window title"));
	title_cmd->execfnc = [this](const QStringList& args) {
		setWindowTitle(args.value(0));
		return QVariant();
	};
	vm::Env::instance()->addCmd(title_cmd);
}

Console::~Console()
{
	qx::Log::unregisterOutput(this);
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

	QFile* fo = new QFile("/home/gejza/.bash_history", this);
	if (!fo->open(QIODevice::ReadWrite|QIODevice::Text)) {
		qWarning() << fo->errorString();
		delete fo;
	}
	else {
		m_historyFile = fo;
		while (1) {
			QByteArray l = m_historyFile->readLine();
			if (l.isEmpty()) {
				break;
			}
			m_history.append(QString::fromUtf8(l).trimmed());
		}
		m_historyPos = m_history.size();
	}
}

void Console::process(bool is_console_app)
{
	if (!m_inputNotifier) {
		if (is_console_app) {
			QMetaObject::invokeMethod(QCoreApplication::instance(), "quit", Qt::QueuedConnection );
		}
	}
	else {
		showPrompt(true);
	}
}

bool Console::lock()
{
	return !__con || __con->hidePrompt();
}

void Console::unlock()
{
	if (__con) {
		__con->showPrompt();
	}
}

void Console::showHelp()
{
	bool pr = hidePrompt();
	vm::Env::instance()->help(out());
	showPrompt(pr);
	out().flush();
}

TermOut &Console::err()
{
	if (::isatty(fileno(stderr)) && ::isatty(fileno(stdout))) {
		return out();
	}
	static TermOut qerr(stderr);
	return qerr;
}

TermOut& Console::out()
{
	static TermOut o(stdout);
	o.setCodec("UTF-8");
	o.setAutoDetectUnicode(true);
	return o;
}

void Console::setWindowTitle(const QString &title)
{
	m_windowTitle = title;
	QTextStream qout(stdout);
	qout << "\x1b]0;" << title << "\x07";
}

void Console::addInputData(const char *c, size_t n)
{
	while (n > 0) {
		if (c[0] == '\033') {
			if (n >= 3 && c[1] == '[') {
				c += 2;
				n -= 2;
				int num = 0;
				while (n > 0 && QChar::isDigit(*c)) {
					num = num * 10 + (*c - '0');
					c++; n--;
				}
				if (!n) {
					return;
				}
				char cc = *c;
				c++; n--;
				onEscSeq(cc, num);
				continue;
			}
			out() << "<";
			while (n > 0) {
				if (QChar::isPrint(*c)) {
					out() << *c;
				}
				else {
					out() << QString("\\%1").arg(*c);
				}
				c++; n--;
			}
			out() << ">";
			return;
		}
		char cc = *c;
		c++; n--;
		if (cc == 4) {
			hidePrompt();
			QMetaObject::invokeMethod(QCoreApplication::instance(), "quit", Qt::QueuedConnection );
			continue;
		}
		if (cc == '\n') {
			runCmd();
			continue;
		}
		if (cc == '\t') {
			onTab();
			continue;

		}
		m_tabPressed = 0;
		addChar(cc);
	}
}

void Console::logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	bool old = lock();
	QElapsedTimer nn;
	nn.start();
	qint64 ms = nn.msecsSinceReference();
	//<< QDateTime::currentDateTime().toString("h:mm:ss.zzz");
	err() << "\033[32m" << QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000));
	if (context.file) {
		err() << "\033[33m" << '[' << context.file << ':' << context.line << ']';
	}
	if (context.category && QLatin1String(context.category) != "default") {
		err() << "\033[1;37m" << '(' << context.category << ')';
	}
	switch (type) {
	case QtDebugMsg:
		err() << "\033[37m|D|";
		break;
	case QtInfoMsg:
		err() << "\033[1;36m|I|";
		break;
	case QtWarningMsg:
		err() << "\033[1;35m|W|";
		break;
	case QtCriticalMsg:
		err() << "\033[1;31m|E|";
		break;
	case QtFatalMsg:
		err() << "\033[1;31m|F|";
		break;
	}
	err() << ' ';
	err() << msg;
	err() << "\033[0m\n";
	err().flush();
	if (old) {
		unlock();
	}
}

void Console::onTab()
{
	m_tabPressed++;
	vm::ContextVm ctx(this);
	vm::Tokenizer t(m_cmd);
	t.is_incomplete = true;
	ctx.parse(t);
	QString pref = t.remainStr();
	QStringList pp = ctx.complete(pref);
	if (pp.isEmpty()) {
		return;
	}
	QString mp = sharedprefix(pp);
	if (mp.size() > pref.size()) {
		mp.remove(0, pref.size());
		m_cmd.append(mp);
		m_cursorPos++;
		if (m_prompted) {
			out() << mp;
			out().flush();
		}
		m_tabPressed = 0;
		return;
	}
	if (m_tabPressed >= 2) {
		hidePrompt();
		out() << pp.join(' ') << '\n';
		showPrompt();
		m_tabPressed = 0;
	}
}

void Console::onNotify()
{
	char buff[32];
	ssize_t n = ::read(STDIN_FILENO, buff, sizeof(buff));
	addInputData(buff, n);
}

void Console::onEscSeq(char c, int n)
{
	Q_UNUSED(n)
	if (c == 'A') {
		moveHistory(-1);
		return;
	}
	if (c == 'B') {
		moveHistory(1);
		return;
	}
	if (c == 'D') {
		out().esc('G', m_prompt.size()+1);
		out().flush();
		return;
	}
	if (c == 'C') {
		out().esc(c);
		out().flush();
		return;
	}

	//hidePrompt();
	out() << '<' << (int)c << '>';
	out().flush();
}

void Console::showPrompt(bool show)
{
	if (m_prompted == show) {
		return;
	}
	Q_ASSERT(m_prompted == false);
	out() << "\033[32;5m" << m_prompt << "\033[0m\033[1m" << m_cmd;
	out().flush();
	m_prompted = true;
}

bool Console::hidePrompt(bool norem)
{
	if (!m_prompted) {
		return false;
	}
	out() << "\033[0m";
	if (norem) {
		out() << '\n';
	}
	else {
		out() << "\r";
		out().esc('K');
	}
	out().flush();
	m_prompted = false;
	return true;
}

void Console::addChar(char c)
{
	if (c == 127) {
		if (!m_cmd.isEmpty()) {
			m_cmd.resize(m_cmd.size()-1);
			m_cursorPos--;
			if (m_prompted) {
				out().esc('D').esc('K');
				out().flush();
			}
		}
		return;
	}
	m_cmd.append(QChar(c));
	m_cursorPos++;
	if (m_prompted) {
		out() << c;
		out().flush();
	}
	//fflush(stdout);
}

void Console::runCmd()
{
	if (m_cmd.isEmpty()) {
		hidePrompt(true);
		showPrompt();
		return;
	}
	hidePrompt(true);
	m_history.append(m_cmd);
	vm::Env::instance()->runCmd(m_cmd, this);
	if (m_historyFile) {
		m_historyFile->write(m_cmd.toUtf8());
		m_historyFile->write("\n", 1);
	}
	m_historyPos = m_history.size();
	m_cmd.clear();
	m_cursorPos = 0;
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
