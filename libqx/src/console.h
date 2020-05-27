#ifndef QX_CONSOLE_H
#define QX_CONSOLE_H

#include "libqx_global.h"
#include "log.h"
#include "vm/context.h"

#include <QObject>
#include <QPointer>
#include <QTextStream>

class QSocketNotifier;

namespace qx {

class TermOut : public QTextStream
{
	using Super = QTextStream;
public:
	explicit TermOut(FILE *fileHandle);
	TermOut& esc(char c, int n = -1);
};

class LIBQX_EXPORT Console : public QObject, public LogOutput, public vm::Context
{
	Q_OBJECT
	Q_PROPERTY(QString windowTitle READ windowTitle WRITE setWindowTitle)
	Q_INTERFACES(qx::LogOutput)
	using Super = QObject;
public:
	explicit Console(QObject *parent = nullptr);
	~Console() override;

	void grabInput();
	void process(bool is_console_app);

	static bool lock();
	static void unlock();

	Q_INVOKABLE void showHelp();

	static TermOut& err();
	static TermOut& out();

	QTextStream & ctx_out() override {return out();}

	void setWindowTitle(const QString& title);
	QString windowTitle() const {return m_windowTitle;}

	Q_SIGNAL void onCmd(char c);

	void addInputData(const char* c, size_t n);

	// log output
	void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;
protected:
	void onNotify();
	void onEscSeq(char c, int n);
	void onTab();

	void showPrompt(bool show = true);
	bool hidePrompt(bool norem = false);
	void addChar(char c);
	void runCmd();
	void moveHistory(int d);

private:
	QSocketNotifier *m_inputNotifier = nullptr;
	QString m_prompt;
	QString m_cmd;
	bool m_prompted = false;
	QStringList m_history;
	int m_historyPos = 0;
	int m_cursorPos = 0;
	QIODevice* m_historyFile = nullptr;
	int m_tabPressed = 0;
	QString m_windowTitle;
};

} // namespace qx

#endif // QX_CONSOLE_H
