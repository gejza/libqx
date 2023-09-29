#include "console.h"
//#include "consoletrait.h"
#include "printout.h"
#include "terminput.h"
//#include "vm/env.h"
//#include "vm/context.h"
//#include "vm/ast.h"
//#include "scriptengine.h"
#include "../console/history.h"
#include "../vm/runner.h"

#include <QSocketNotifier>
#include <QTextStream>
#include <QDebug>
#include <QStandardPaths>
#include <QJSEngine>

#ifndef Q_OS_WIN
#define ENABLE_TERM
#endif

#include <unistd.h> //Provides STDIN_FILENO
#ifdef Q_OS_UNIX
#include <termios.h>
#endif
#include <iostream>
#include <QCoreApplication>
#include <QFile>
#include <QElapsedTimer>

#ifdef ENABLE_TERM
#include <termios.h>
#endif

namespace qx {
namespace io {

#ifdef ENABLE_TERM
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

/* Read 1 character without echo */
//char getch(void)
//{
//	return getchar();
//}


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

/*class ConsoleContext : public vm::Context
{
	using Super = vm::Context;
public:
	ConsoleContext(Console* c) : Super(nullptr), con(c) {}
	Console* con = nullptr;
	QIODevice * cout() override {return con;}
};*/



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
	//qx::Log::unregisterOutput(this);
	hidePrompt();

}

void Console::exec(const QString &src)
{
    if (m_runner) {
        QString out = m_runner->exec(src);
        if (!out.isEmpty()) {
            PrintOut::global().writeToOutLn(PrintOut::Channel::StdOut, out);
        }
    }

    /*if (m_trait) {
		QString ret = m_trait->exec(src);
		if (!ret.isEmpty()) {
        }d
    }*/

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
	if (!m_termInput) {
		m_termInput = new TermInput(this);
		connect(m_termInput, &TermInput::readyRead, this, &Console::onReadyRead);
	}

	setWindowTitle(QCoreApplication::applicationName());
}

void Console::process(bool is_console_app)
{
	if (!m_termInput) {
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
			for (size_t i=0;i < n;++i) {
				addChar(c[i]);
			}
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

void Console::setCmdFromHistory(const QString& cmd)
{
    hidePrompt();
    m_cmd.set(cmd);
    showPrompt();
}

void Console::setHistory(console::History* hist)
{
    m_history = hist;
    if (m_history) {
        connect(m_history, &console::History::lineActivated, this, &Console::setCmdFromHistory);
    }
}

void Console::setRunner(vm::Runner* runner)
{
    m_runner = runner;
}

void Console::onReadyRead()
{
	QByteArray d = m_termInput->readAll();
	addInputData(d.data(), d.size());
}

//void Console::logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
//{
//	Super::logMessage(type, context, msg);
//	showPrompt();
//}

void Console::onTab()
{
	m_tabPressed++;

	QStringList pp;
	QString pref;

    qInfo() << "Tab" << m_cmd.beforeCursor();
    if (m_runner) {
        pp = m_runner->complete(m_cmd.beforeCursor(), pref);
    }
    /*else {

		ConsoleContext ccon(this);
		ccon.con = this;
		vm::Ast ctx(vm::NamespaceRef::global(), &ccon);
		vm::ObjRef ret = ctx.parse(m_cmd, true);
		qInfo() << "Return" << ret->displayName() << ret->dumpAll();
		pref = ctx.remainStr();
		pp = ret->lsm(pref);

    }*/



    /*	MemberList ret;
    {
        QJSValueIterator it(val.prototype());
        if (!it.hasNext()) {
            vmInfo() << val.toString();
        }
        while (it.hasNext()) {
            it.next();
            if (it.name() == "chapters") {
                continue;
            }
            ret << Member{Member::Type::Child, it.name()};
        }
    }
    {
        QJSValueIterator it(val);
        if (!it.hasNext()) {
            qInfo() << val.toString();
        }
        while (it.hasNext()) {
            it.next();
            if (it.name() == "chapters") {
                continue;
            }
            ret << Member{Member::Type::Property, it.name()};
        }
    }
    return ret;*/

	if (pp.isEmpty()) {
		return;
	}
	QString mp = sharedprefix(pp);
	if (mp.size() > pref.size()) {
		mp.remove(0, pref.size());
		m_cmd.replace(mp);
		//if (isPrompted()) {
		//	writePrompt(mp);
		//}
		showPrompt();
		m_tabPressed = 0;
		return;
	}
	if (m_tabPressed >= 2) {
		hidePrompt();
		PrintOut::global().writeToOutLn(PrintOut::Channel::Interactive, pp.join(' '));
		showPrompt();
		m_tabPressed = 0;
	}
}

void Console::onEscSeq(char c, int n)
{
    qInfo() << "Escape" << c << n;
	Q_UNUSED(n)
    if (c == 'A' && m_history) {
        m_history->moveHistory(-1);
		return;
	}
    if (c == 'B' && m_history) {
        m_history->moveHistory(1);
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
	m_cmd.input(QString("<%1>").arg(c));
}

void Console::showPrompt()
{
	LineBlockList lb;
	lb.addString(Qt::white, m_prompt);
	if (!m_cmd.text.isEmpty()) {
		lb.addString(m_cmd.text);
	}
	PrintOut::global().writePrompt(lb, m_prompt.size()+m_cmd.cursor+1);
}

void Console::hidePrompt(bool finish)
{
	if (finish) {
		PrintOut::global().finishPrompt();
	}
	else {
		PrintOut::global().clearPrompt();
	}
}

void Console::addChar(char c)
{
	if (c == 127) {
		if (m_cmd.backspace()) {
			showPrompt();
		}
		return;
	}
	m_cmd.input(QChar(c));
	showPrompt();
}

void Console::runCmd()
{
	if (m_cmd.isEmpty()) {
		hidePrompt(true);
		showPrompt();
		return;
	}
	QString cmd = m_cmd.text;
	hidePrompt(true);
	m_cmd.clear();
    m_history->addCommand(cmd);
	exec(cmd);
	showPrompt();
}

} // namespace io
} // namespace qx
