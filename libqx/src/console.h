#ifndef QX_CONSOLE_H
#define QX_CONSOLE_H

#include "libqx_global.h"
#include "log.h"
#include "stdstream.h"
#include "vm/context.h"


#include <QPointer>
#include <QTextStream>

class QSocketNotifier;

namespace qx {

class LIBQX_EXPORT Console : public StdStream
{
	Q_OBJECT
	Q_PROPERTY(QString windowTitle READ windowTitle WRITE setWindowTitle)
	//Q_INTERFACES(qx::LogOutput)
	using Super = StdStream;
public:
	using ExecFnc = std::function<void(const QString &)>;
	using CompFnc = std::function<QStringList(const QString &, QString& pref)>;

	explicit Console(QObject *parent = nullptr);
	~Console() override;

	void setExecFunc(ExecFnc fnc) {m_execFnc = fnc;}
	void setCompleteFunc(CompFnc fnc) {m_compFnc = fnc;}

	void exec(const QString& src);

	void grabInput();
	void process(bool is_console_app);

	// Q_INVOKABLE void showHelp();

//	static TermOut& err();
//	static TermOut& out();

	Q_INVOKABLE void setWindowTitle(const QString& title);
	QString windowTitle() const {return m_windowTitle;}

	//Q_SIGNAL void onCmd(char c);
	Q_SIGNAL void onObjRef(const vm::ObjRef& ref);

	void addInputData(const char* c, size_t n);

	void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;
protected:
	void onNotify();
	void onEscSeq(char c, int n);
	void onTab();

	void showPrompt();
	//bool hidePrompt(bool norem = false);
	void addChar(char c);
	void runCmd();
	void moveHistory(int d);

private:
	QSocketNotifier *m_inputNotifier = nullptr;
	QString m_prompt;
	QString m_cmd;
	QStringList m_history;
	int m_historyPos = 0;
	int m_cursorPos = 0;
	QIODevice* m_historyFile = nullptr;
	int m_tabPressed = 0;
	QString m_windowTitle;
	ExecFnc m_execFnc;
	CompFnc m_compFnc;
};

} // namespace qx

#endif // QX_CONSOLE_H
