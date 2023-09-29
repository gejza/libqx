#ifndef QX_UI_CONSOLEWIDGET_H
#define QX_UI_CONSOLEWIDGET_H

#include "../libqxwidgets_global.h"
#include "widget2.h"

#include <qx/log.h>

//#include <qx/vm/context.h>

#include <QAbstractItemModel>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPointer>
#include <QPointer>
#include <QWidget>
class QLineEdit;
class QPlainTextEdit;
class QJSValue;

namespace qx {
namespace console {
class History;
}
namespace vm {
class  Runner;
}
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
	void complete(QCompleter *c);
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
	void setHiglight(const QString& str)
	{
		int cp = cursorPosition();
		QString t = input();
		int n = cp;
		while (n > 0 && t.at(n-1).isLetterOrNumber()) {
			n--;
		}
		setInput(t.left(n) + str);
		setCursorPosition(cp);
	}
	InputEdit *editor() const
	{
		return m_inputEdit;
	}
Q_SIGNALS:
	void lineEntered(const QString &contents);
	void lineEdited(const QString &contents);
	void lineCurrent(const QString &contents);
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


class CompModel : public QAbstractListModel
{
	Q_OBJECT
	using Super = QAbstractListModel;
public:
	explicit CompModel(QObject *parent = nullptr) : Super(parent) {}

	int rowCount(const QModelIndex &parent = QModelIndex()) const override {Q_UNUSED(parent);return _rows.count();}
	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
	QStringList _rows;
	void setList(const QStringList& lst) {
		beginResetModel();
		_rows = lst;
		endResetModel();
	}
};

class LIBQXWIDGETS_EXPORT ConsoleWidget : public Widget2, public LogOutput
{
	Q_OBJECT
    using Super = Widget2;
public:
	explicit ConsoleWidget(QWidget *parent = nullptr);
	~ConsoleWidget() override;

    //void setTrait(qx::io::ConsoleTrait* trait) {m_trait = trait;}

	//Q_SIGNAL void execute(const QString& cmd);
	Q_INVOKABLE void appendInfo(const QString &str);
	Q_INVOKABLE void appendWarning(const QString &str);
	Q_INVOKABLE void appendError(const QString &str);
	void dumpValue(const QJSValue& val);
	void appendScript(const QString &str);
	void appendScriptResult(const QString &tempName, const QString &result);

	void logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg) override;

    void setHistory(console::History* hist);
    void setRunner(vm::Runner* runner);

    void setCmdFromHistory(const QString& cmd);
protected:
	void changeEvent(QEvent *e) override;
	bool focusNextPrevChild(bool next) override;
	void keyPressEvent(QKeyEvent *event) override;

	void executeScript(const QString& cmd);

	void retranslateUi();

	void onTab();

	void complete(const QString& txt);
private:
	ConsoleOutput *m_output = nullptr;
	CommandLine *m_cmdLine = nullptr;

    QPointer<vm::Runner> m_runner;
    QPointer<console::History> m_history;
	QString m_currentInput;
	//QPointer<qx::ScriptEngine> m_eng;
	QString m_cmdOutput;
	QTextStream m_outStr;
    //io::ConsoleTrait* m_trait = nullptr;
	QCompleter* m_comp = nullptr;
	CompModel* m_comModel = nullptr;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_CONSOLEWIDGET_H
