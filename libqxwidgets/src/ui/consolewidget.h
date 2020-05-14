#ifndef QX_UI_CONSOLEWIDGET_H
#define QX_UI_CONSOLEWIDGET_H

#include "../libqxwidgets_global.h"

#include <QPointer>
#include <QWidget>
class QLineEdit;
class QPlainTextEdit;
class QJSValue;

namespace qx {
class ScriptEngine;
namespace ui {

class LIBQXWIDGETS_EXPORT ConsoleWidget : public QWidget
{
	Q_OBJECT
	using Super = QWidget;
public:
	explicit ConsoleWidget(QWidget *parent = nullptr);
	void setEngine(qx::ScriptEngine* eng);
	Q_SIGNAL void execute(const QString& cmd);
	Q_INVOKABLE void appendInfo(const QString &str);
	Q_INVOKABLE void appendWarning(const QString &str);
	Q_INVOKABLE void appendError(const QString &str);
	void dumpValue(const QJSValue& val);
	void appendScript(const QString &str);
	void appendScriptResult(const QString &tempName, const QString &result);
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
