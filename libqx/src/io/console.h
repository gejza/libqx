#ifndef QX_IO_CONSOLE_H
#define QX_IO_CONSOLE_H

#include "../libqx_global.h"

#include "../log.h"
//#include "stdstream.h"
//#include "../vm/context.h"
#include "inputcontrol.h"


#include <QObject>
#include <QPointer>
#include <QTextStream>

class QSocketNotifier;

namespace qx {
namespace console {
class History;
}
namespace vm {
class  Runner;
}
namespace io {

//class ConsoleTrait;
class TermInput;

class LIBQX_EXPORT Console : public QObject
{
	Q_OBJECT
	Q_PROPERTY(QString windowTitle READ windowTitle WRITE setWindowTitle)
	//Q_INTERFACES(qx::LogOutput)
	using Super = QObject;
public:
	explicit Console(QObject *parent = nullptr);
	~Console() override;

    //void setTrait(ConsoleTrait* trait) {m_trait = trait;}

	void exec(const QString& src);

	void grabInput();
	void process(bool is_console_app);

	// Q_INVOKABLE void showHelp();

//	static TermOut& err();
//	static TermOut& out();

	Q_INVOKABLE void setWindowTitle(const QString& title);
	QString windowTitle() const {return m_windowTitle;}

	//Q_SIGNAL void onCmd(char c);
    //Q_SIGNAL void onObjRef(const vm::ObjRef& ref);

	void addInputData(const char* c, size_t n);

	//void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;
    void setCmdFromHistory(const QString& cmd);
    void setHistory(console::History* hist);
    void setRunner(vm::Runner* runner);
protected:
	void onReadyRead();
	void onEscSeq(char c, int n);
	void onTab();

	void showPrompt();
	void hidePrompt(bool finish = false);
	//bool isPrompted() const;
	void addChar(char c);
	void runCmd();
    //void moveHistory(int d);

private:
	TermInput* m_termInput = nullptr;
	QString m_prompt;
	InputControl m_cmd;
    QPointer<console::History> m_history;
    QPointer<vm::Runner> m_runner;

	int m_tabPressed = 0;
	QString m_windowTitle;
//	ConsoleTrait* m_trait = nullptr;
};

} // namespace io
} // namespace qx

#endif // QX_IO_CONSOLE_H
