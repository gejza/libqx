#ifndef QX_UI_CONSOLEWIDGET_H
#define QX_UI_CONSOLEWIDGET_H

#include "../libqxwidgets_global.h"

#include <qx/log.h>

#include <QPointer>
#include <QWidget>
class QLineEdit;
class QPlainTextEdit;
class QJSValue;

namespace qx {
class ScriptEngine;
namespace ui {

class LIBQXWIDGETS_EXPORT ConsoleWidget : public QWidget, public LogOutput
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
protected:
	void changeEvent(QEvent *e) override;

	void executeScript();

	void moveHistory(int direction);

	void retranslateUi();
private:
	QPlainTextEdit *m_output;
	QLineEdit *m_cmdLine;
	QStringList mHistory;
	int mHistoryPosition = 0;
	QPointer<qx::ScriptEngine> m_eng;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_CONSOLEWIDGET_H
