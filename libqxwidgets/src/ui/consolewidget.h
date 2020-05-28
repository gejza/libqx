#ifndef QX_UI_CONSOLEWIDGET_H
#define QX_UI_CONSOLEWIDGET_H

#include "../libqxwidgets_global.h"

#include <qx/log.h>
#include <qx/vm/context.h>

#include <QHBoxLayout>
#include <QLabel>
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

class PromptLabel : public QLabel
{
	using Super = QLabel;
public:
	explicit PromptLabel(QWidget *parent = nullptr);
	QSize sizeHint() const;
};

class InputEdit : public QLineEdit
{
	using Super = QLineEdit;
public:
	explicit InputEdit(QWidget *parent = nullptr);
};

class CommandLine : public QWidget
{
	Q_OBJECT
	using Super = QWidget;
public:
	explicit CommandLine(QWidget *parent = nullptr);
	QString prompt() const
	{
		return m_promptLabel->text();
	}
	void setPrompt(const QString &prompt)
	{
		m_promptLabel->setText(prompt);
	}
	QString input() const
	{
		return m_inputEdit->text();
	}
	void setInput(const QString &input)
	{
		m_inputEdit->setText(input);
	}
	int cursorPosition() const
	{
		return m_inputEdit->cursorPosition();
	}
	void setCursorPosition(int position)
	{
		m_inputEdit->setCursorPosition(position);
	}
	QWidget *editor() const
	{
		return m_inputEdit;
	}
Q_SIGNALS:
	void lineEntered(const QString &contents);
	void lineEdited(const QString &contents);
private Q_SLOTS:
	void onReturnPressed();
private:
	PromptLabel *m_promptLabel = nullptr;
	InputEdit *m_inputEdit = nullptr;
};

class ConsoleOutput : public QPlainTextEdit
{
	using Super = QPlainTextEdit;
public:
	explicit ConsoleOutput(QWidget *parent = nullptr);
	void scrollToBottom();
	int charactersPerLine() const;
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
	bool focusNextPrevChild(bool next) override;
	void keyPressEvent(QKeyEvent *event) override;

	void executeScript(const QString& cmd);

	void moveHistory(int direction);

	void retranslateUi();
private:
	ConsoleOutput *m_output = nullptr;
	CommandLine *m_cmdLine = nullptr;
	QStringList mHistory;
	int mHistoryPosition = 0;
	QString newInput;
	//QPointer<qx::ScriptEngine> m_eng;
	QString m_cmdOutput;
	QTextStream m_outStr;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_CONSOLEWIDGET_H
