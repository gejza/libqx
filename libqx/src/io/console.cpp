#include "console.h"
#include "consoletrait.h"
//#include "vm/env.h"
//#include "vm/context.h"
//#include "vm/ast.h"
//#include "scriptengine.h"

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
namespace io {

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

class ConsoleContext : public vm::Context
{
	using Super = vm::Context;
public:
	ConsoleContext(Console* c) : Super(nullptr), con(c) {}
	Console* con = nullptr;
	QIODevice * cout() override {return con;}
};



Console* __con = nullptr;

Console::Console(QObject *parent)
	: Super(parent)
{
	__con = this;
	m_prompt = "> ";

//	vm::Env::instance()->addCmdV<void>("help", std::bind(&Console::showHelp, this))
//			->setDescription(tr("Show help"));

	/*
	auto* title_cmd = new vm::Command("title");
	title_cmd->setDescription(tr("Set window title"));
	title_cmd->execfnc = [this](Context *ctx) {
		setWindowTitle(args.value(0));
		return QVariant();
	};
	vm::Env::instance()->addCmd(title_cmd);
	*/
}

Console::~Console()
{
	qx::Log::unregisterOutput(this);
	hidePrompt();
	if (m_inputNotifier) {
		resetTermios();
	}
}

void Console::exec(const QString &src)
{
	if (m_trait) {
		QString ret = m_trait->exec(src);
		if (!ret.isEmpty()) {
			QTextStream qout(stdout);
			qout << ret << '\n';
		}
	}
	/*
	ConsoleContext ccon(this);
	{
		vm::Ast sp(vm::NamespaceRef::global(), &ccon);
		vm::ObjRef ref = sp.parse(src);
		if (ref.isError()) {
			ccon.ctx_err(ref.value<vm::ErrorRef>()->error);
			return;
		}
		emit onObjRef(ref);
		TermOut(ccon.cout()) << "Ref:" << ref->dumpAll() << '\n';
		{
			QFile f("test.dot");
			f.open(WriteOnly);
			QTextStream o(&f);
			o << "graph ast {\n";
			ref->dumpDot(o);
			o << "}\n";
		}
		QVariant ret = ref->eval(&ccon);
		if (ret.isValid()) {
			TermOut(ccon.cout()) << "Ret:" << ret.type() << ":" << ret.typeName() << ":" << ret.toString() << '\n';

		}
	}
	*/

	//return;

	//vm::Env::instance()->runCmd(src, &ccon);
//	{
//		JSContext ctx(ScriptEngine::instance()->engine(), &ccon);
//		ctx.parse(m_cmd);
//		ctx.run();
//	}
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

	//QFile* fo = new QFile("/home/gejza/.bash_history", this);
	QFile* fo = new QFile("/home/gejza/.qx_history", this);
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

	setWindowTitle(QCoreApplication::applicationName());
}

void Console::process(bool is_console_app)
{
	if (!m_inputNotifier) {
		if (is_console_app) {
			QMetaObject::invokeMethod(QCoreApplication::instance(), "quit", Qt::QueuedConnection );
		}
	}
	else {
		showPrompt();
	}
}

//void Console::showHelp()
//{
//	bool pr = hidePrompt();
//	vm::Env::instance()->help(out());
//	showPrompt(pr);
//	out().flush();
//}

//TermOut &Console::err()
//{
//	if (::isatty(fileno(stderr)) && ::isatty(fileno(stdout))) {
//		return out();
//	}
//	static TermOut qerr(stderr);
//	return qerr;
//}

//TermOut& Console::out()
//{
//	static TermOut o(stdout);
//	o.setCodec("UTF-8");
//	o.setAutoDetectUnicode(true);
//	return o;
//}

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
			printEscaped(c, n);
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
	Super::logMessage(type, context, msg);
	showPrompt();
}

void Console::onTab()
{
	m_tabPressed++;

	QStringList pp;
	QString pref;
	if (m_trait) {
		pp = m_trait->complete(m_cmd.beforeCursor(), pref);
	}
	else {
		/*
		ConsoleContext ccon(this);
		ccon.con = this;
		vm::Ast ctx(vm::NamespaceRef::global(), &ccon);
		vm::ObjRef ret = ctx.parse(m_cmd, true);
		qInfo() << "Return" << ret->displayName() << ret->dumpAll();
		pref = ctx.remainStr();
		pp = ret->lsm(pref);
		*/
	}

	if (pp.isEmpty()) {
		return;
	}
	QString mp = sharedprefix(pp);
	if (mp.size() > pref.size()) {
		mp.remove(0, pref.size());
		m_cmd.replace(mp);
		if (isPrompted()) {
			writePrompt(mp);
		}
		m_tabPressed = 0;
		return;
	}
	if (m_tabPressed >= 2) {
		hidePrompt();
		TermOut(this) << pp.join(' ') << '\n';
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
		hidePrompt();
		m_cmd.moveCursor(-1);
		showPrompt();
		return;
		//TermOut(this).esc('G', m_prompt.size()+1);
		//return;
	}
	if (c == 'C') {
		hidePrompt();
		m_cmd.moveCursor(1);
		showPrompt();
		return;
		//TermOut(this).esc(c);
		//return;
	}

	//hidePrompt();
	TermOut(this) << '<' << (int)c << '>';
}

void Console::showPrompt()
{
	if (isPrompted()) {
		return;
	}

	writeProgress("Task", m_cmd.cursor);
	return;
	writePrompt("\033[32;1m");
	writePrompt(m_prompt);
	writePrompt("\033[0m\033[1m");
	writePrompt(m_cmd.text);
	writePrompt(QString("\033[%1G").arg(m_prompt.size()+m_cmd.cursor+1));


}

//bool Console::hidePrompt(bool norem)
//{
//	if (!m_prompted) {
//		return false;
//	}
//	out() << "\033[0m";
//	if (norem) {
//		out() << '\n';
//	}
//	else {
//		out() << "\r";
//		out().esc('K');
//	}
//	out().flush();
//	m_prompted = false;
//	return true;
//}

void Console::addChar(char c)
{
	if (c == 127) {
		if (m_cmd.backspace()) {
			if (isPrompted()) {
				writePrompt("\033[D\033[K");
			}
		}
		return;
	}
	if (isPrompted()) {
		hidePrompt();
		m_cmd.input(QChar(c));
		showPrompt();
	}
	else {
		m_cmd.input(QChar(c));
	}

	/*if (isPrompted()) {
		QString cc;
		cc.append(QChar(c));
		writePrompt(cc);
	}*/

}

void Console::runCmd()
{
	if (m_cmd.isEmpty()) {
		finishPrompt();
		showPrompt();
		return;
	}
	QString cmd = m_cmd.text;
	finishPrompt();
	m_cmd.clear();
	m_history.append(cmd);
	exec(cmd);
	if (m_historyFile) {
		m_historyFile->write(cmd.toUtf8());
		m_historyFile->write("\n", 1);
	}
	m_historyPos = m_history.size();
	showPrompt();
}

void Console::moveHistory(int d)
{
	int newPosition = qBound(0, m_historyPos + d, m_history.size());
	if (newPosition == m_historyPos)
		return;
	hidePrompt();
	if (newPosition < m_history.size()) {
		m_cmd.set(m_history.at(newPosition));
	}
	else {
		m_cmd.clear();
	}
	m_historyPos = newPosition;
	showPrompt();
}

} // namespace io
} // namespace qx
