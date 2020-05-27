#ifndef QX_UI_CONSOLEWIDGET_H
#define QX_UI_CONSOLEWIDGET_H

#include "../libqxwidgets_global.h"

#include <qx/log.h>
#include <qx/vm/context.h>

#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPointer>
#include <QWidget>
class QLineEdit;
class QPlainTextEdit;
class QJSValue;

namespace qx {
class ScriptEngine;
namespace ui {

class CmdLine : public QLineEdit
{
	using Super = QLineEdit;
public:
	explicit CmdLine(QWidget *parent = nullptr) : Super(parent) {}
	void keyPressEvent(QKeyEvent *event) override;
};

class LIBQXWIDGETS_EXPORT ConsoleWidget : public QWidget, public LogOutput, public vm::Context
{
	Q_OBJECT
	using Super = QWidget;
public:
	explicit ConsoleWidget(QWidget *parent = nullptr);
	~ConsoleWidget() override;
	void setEngine(qx::ScriptEngine* eng);
	Q_SIGNAL void execute(const QString& cmd);
	Q_INVOKABLE void appendInfo(const QString &str);
	Q_INVOKABLE void appendWarning(const QString &str);
	Q_INVOKABLE void appendError(const QString &str);
	void dumpValue(const QJSValue& val);
	void appendScript(const QString &str);
	void appendScriptResult(const QString &tempName, const QString &result);

	void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;

	QTextStream & ctx_out() override {return m_outStr;}
protected:
	void changeEvent(QEvent *e) override;
	bool eventFilter(QObject *obj, QEvent *event) override;

	void executeScript();

	void moveHistory(int direction);

	void retranslateUi();
private:
	QPlainTextEdit *m_output = nullptr;
	CmdLine *m_cmdLine = nullptr;
	QStringList mHistory;
	int mHistoryPosition = 0;
	//QPointer<qx::ScriptEngine> m_eng;
	QString m_cmdOutput;
	QTextStream m_outStr;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_CONSOLEWIDGET_H
