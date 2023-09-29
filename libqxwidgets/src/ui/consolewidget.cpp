#include "consolewidget.h"

#include <qx/vm/runner.h>

#include <qx/htmlformater.h>
//#include <qx/io/consoletrait.h>
#include <qx/io/iostream.h>
#include <qx/console/history.h>

#include <QAbstractItemView>
#include <QBoxLayout>
#include <QCompleter>
#include <QElapsedTimer>
#include <QJSEngine>
#include <QJSValue>
#include <QJSValueIterator>
#include <QLineEdit>
#include <QMetaProperty>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollBar>
#include <QShortcut>
#include <QTextStream>

namespace qx {
namespace ui {

/*
class ConsoleContext : public io::IOStream,  public vm::Context
{
	using Super = io::IOStream;
public:
	ConsoleContext(ConsoleOutput* c) : Super(c), vm::Context(nullptr), con(c) {
		open(WriteOnly);
	}
	ConsoleOutput* con = nullptr;
	QIODevice * cout() override {return this;}

	qint64 writeData(const char *data, qint64 len) override {
		con->appendHtml(QString("<pre><span style='color:%1'>").arg(QColor(color).name()) + QString::fromUtf8(data, len).toHtmlEscaped() +
								   QLatin1String("</span></pre>"));
		return len;
	}

	void setColor(Qt::GlobalColor c) override {
		color = c;
	}
	void resetColor() override {
		color = Qt::gray;
	}

	Qt::GlobalColor color = Qt::gray;

};*/

PromptLabel::PromptLabel(QWidget *parent)
	: Super(parent)
{
	setFrameShape(QFrame::NoFrame);
	setFrameStyle(QFrame::NoFrame);
	setIndent(0);
	setMargin(0);
	setSizePolicy(QSizePolicy::Minimum, sizePolicy().verticalPolicy());
	setAlignment(Qt::AlignHCenter);
}

QSize PromptLabel::sizeHint() const {
	QFontMetrics fm(font());
	return fm.size(0, text()) + QSize(8, 2);
}

InputEdit::InputEdit(QWidget *parent)
	: Super(parent)
{
	setFrame(false);
	setSizePolicy(QSizePolicy::MinimumExpanding, sizePolicy().verticalPolicy());
	setClearButtonEnabled(true);
}

void InputEdit::complete(QCompleter* c)
{
	QRect cr = cursorRect();
	cr.setWidth(c->popup()->sizeHintForColumn(0) + c->popup()->verticalScrollBar()->sizeHint().width());
	c->complete(cr);
}

CommandLine::CommandLine(QWidget *parent)
	: Super(parent)
{
	m_promptLabel = new PromptLabel();
	m_inputEdit = new InputEdit();
	QHBoxLayout *hbox = new QHBoxLayout(this);
	hbox->setSpacing(0);
    hbox->setContentsMargins(0,0,0,0);
	hbox->addWidget(m_promptLabel);
	hbox->addWidget(m_inputEdit);
	connect(m_inputEdit, &InputEdit::returnPressed, this, &CommandLine::onReturnPressed);
	connect(m_inputEdit, &InputEdit::textEdited, this, &CommandLine::lineEdited);
	connect(m_inputEdit, &InputEdit::cursorPositionChanged, [this](int, int newp){
		emit lineCurrent(m_inputEdit->text().left(newp));
	});
	setFocusProxy(m_inputEdit);
	m_inputEdit->setPlaceholderText(tr("Command"));
}

void CommandLine::onReturnPressed()
{
	QString text = m_inputEdit->text();
	m_inputEdit->clear();
	emit lineEntered(text);
}

ConsoleOutput::ConsoleOutput(QWidget *parent)
	: Super(parent)
{
	setFrameShape(QFrame::NoFrame);
	setFrameStyle(QFrame::NoFrame);
	setReadOnly(true);
	// ### there's no context menu when the edit can't have focus,
	//     even though you can select text in it.
	//        setFocusPolicy(Qt::NoFocus);
	setMaximumBlockCount(2500);
	//setWordWrapMode(QTextOption::NoWrap);
}

void ConsoleOutput::scrollToBottom()
{
	QScrollBar *bar = verticalScrollBar();
	bar->setValue(bar->maximum());
}

int ConsoleOutput::charactersPerLine() const
{
	QFontMetrics fm(font());
	return width() / fm.maxWidth();
}

ConsoleWidget::ConsoleWidget(QWidget *parent)
	: Super(parent), m_outStr(&m_cmdOutput)
{

	m_output = new ConsoleOutput(this);
	m_cmdLine = new CommandLine(this);
	m_cmdLine->setPrompt("con>");
	m_comModel = new CompModel();
	m_comModel->_rows = QStringList{"app", "con", "eeerr"};
	for (int i=0;i < metaObject()->propertyCount();i++) {
		m_comModel->_rows.append(metaObject()->property(i).name());
	}
    m_comp = new QCompleter(m_comModel, this);
    m_comp->setCompletionMode(QCompleter::PopupCompletion);
	m_comp->setWidget(m_cmdLine->editor());

	connect(m_cmdLine, &CommandLine::lineCurrent, this, &ConsoleWidget::complete);
	//connect(m_cmdLine->editor(), &QLineEdit::textChanged, m_comp, &QCompleter::setCompletionPrefix);

	//m_cmdLine->editor()->setCompleter(m_comp);
	connect(m_comp, QOverload<const QString &>::of(&QCompleter::highlighted),
         [this](const QString &text){
		m_cmdLine->setHiglight(text);
	});
	connect(m_comp, QOverload<const QString &>::of(&QCompleter::activated),
         [this](const QString &text){
		qInfo() << "Activate" << text;
	});

	connect(m_cmdLine, &CommandLine::lineEntered, this, &ConsoleWidget::executeScript);
	connect(m_cmdLine, &CommandLine::lineEdited, this, [this](const QString& content){
        //if (m_historyPosition >= m_history.size()) {
			m_currentInput = content;
        //}
	});


	setObjectName(QLatin1String("ConsoleDock"));

    auto* layout = new QVBoxLayout;
    layout->setContentsMargins(0,0,0,0);
	layout->setSpacing(0);

	m_output->setReadOnly(true);

#ifndef QT_NO_STYLE_STYLESHEET
	//TODO: font for other platforms
	QString sheet = QString::fromLatin1("font-size: 16px; font-family: \"Source Code Pro\";"
										"background: black; color: aquamarine");
	m_output->setStyleSheet(sheet);
	m_cmdLine->setStyleSheet(sheet);
#endif

	/*
	QFont f("Source Code Pro", 12);
	QFontMetrics metrics(f);
//	QFont font;
//#ifdef Q_OS_WIN
//    font.setFamily("Courier New");
//#elif defined(Q_OS_MACOS)
//    font.setFamily("Monaco");
//#else
//    font.setFamily("Ubuntu Mono");
//#endif
	f.setFixedPitch(true);
	f.setPointSize(10);
	f.setStyleHint(QFont::Monospace);
	m_cmdLine->setFont(f);
	*/

	QPalette p = m_output->palette();
	p.setColor(QPalette::Base, Qt::black);
	p.setColor(QPalette::Text, Qt::lightGray);
	//m_output->setPalette(p);

	//palette.setColor(QPalette::Active, QPalette::Base, QColor("#000000"));
	//palette.setColor(QPalette::Inactive, QPalette::Base, QColor("#111111"));
	//mLineEdit->setPalette(p);
	//m_cmdLine->setPalette(p);

	//m_cmdLine->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
//	m_cmdLine->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
//	m_cmdLine->setFrameStyle(QFrame::NoFrame);
//	m_cmdLine->setLineWrapMode(QPlainTextEdit::WidgetWidth);


	layout->addWidget(m_output);
	layout->addWidget(m_cmdLine);

    setContentLayout(layout);

//    auto& logger = LoggingInterface::instance();
//    connect(&logger, &LoggingInterface::info, this, &ConsoleDock::appendInfo);
//    connect(&logger, &LoggingInterface::warning, this, &ConsoleDock::appendWarning);
//    connect(&logger, &LoggingInterface::error, this, &ConsoleDock::appendError);

	//mHistory = session::commandHistory;

//    connect(this, &QDockWidget::visibilityChanged, this, [this](bool visible) {
//        if (visible)
//            mLineEdit->setFocus();
//    });

	retranslateUi();

}

ConsoleWidget::~ConsoleWidget()
{
	qx::Log::unregisterOutput(this);
}

void ConsoleWidget::appendInfo(const QString &str)
{
	m_output->appendHtml(QLatin1String("<pre>") + str.toHtmlEscaped() +
							   QLatin1String("</pre>"));
}

void ConsoleWidget::appendWarning(const QString &str)
{
	m_output->appendHtml(QLatin1String("<pre style='color:orange'>") + str.toHtmlEscaped() +
							   QLatin1String("</pre>"));
}

void ConsoleWidget::appendError(const QString &str)
{
	m_output->appendHtml(QLatin1String("<pre style='color:red'>") + str.toHtmlEscaped() +
							   QLatin1String("</pre>"));
}

void ConsoleWidget::dumpValue(const QJSValue &val)
{
	if (!val.isObject()) {
		appendInfo(val.toString());
		return;
	}
	//str.append("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"2px\">");
	QJSValueIterator it(val);
	while (it.hasNext()) {
		it.next();
		if (it.name() == "chapters") {
			continue;
		}
		//str.append("<div style='color:lightblue'>");
		QString str;
		str.append(it.name());
		str.append(" = ");
		str.append(it.value().toString());
		//str.append("</div>\n");
		m_output->appendPlainText(str);
	}
	//str.append("</table>");
	//m_output->appendHtml(str);
}

void ConsoleWidget::appendScript(const QString &str)
{
	m_output->appendHtml(QLatin1String("<pre style='color:lightgreen'>") + str.toHtmlEscaped() +
							   QLatin1String("</pre>"));
}

void ConsoleWidget::appendScriptResult(const QString &tempName, const QString &result)
{
	m_output->appendHtml(QLatin1String("<pre><span style='color:gray'>") + tempName.toHtmlEscaped() +
							   QLatin1String("&nbsp;=&nbsp;</span>") + result.toHtmlEscaped() +
						 QLatin1String("</pre>"));
}

void ConsoleWidget::logMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
	QString outs;
	HtmlFormater out(&outs);
	out << "<pre>";
	QElapsedTimer nn;
	nn.start();
	qint64 ms = nn.msecsSinceReference();
	//<< QDateTime::currentDateTime().toString("h:mm:ss.zzz");
	out.setColor(Qt::green) << QString::asprintf("%6d.%03d", uint(ms / 1000), uint(ms % 1000));
	if (context.file) {
		out.setColor(Qt::yellow) << '[' << context.file << ':' << context.line << ']';
	}
	if (context.category && QLatin1String(context.category) != "default") {
		out.setColor(Qt::white) << '(' << context.category << ')';
	}
	switch (type) {
	case QtDebugMsg:
		out.setColor(Qt::gray) << "|D|";
		break;
	case QtInfoMsg:
		out.setColor(Qt::cyan) << "|I|";
		break;
	case QtWarningMsg:
		out.setColor(Qt::magenta) << "|W|";
		break;
	case QtCriticalMsg:
		out.setColor(Qt::red) << "|E|";
		break;
	case QtFatalMsg:
		out.setColor(Qt::red) << "|F|";
		break;
	}
	out << ' ';
	out << msg.toHtmlEscaped();
	out.finishSpan();
    out << "</pre>";
    m_output->appendHtml(outs);
}

void ConsoleWidget::setHistory(console::History* hist)
{
    m_history  = hist;
    if (hist) {
        connect(m_history, &console::History::lineActivated, this, &ConsoleWidget::setCmdFromHistory);
    }
}

void ConsoleWidget::setRunner(vm::Runner* runner)
{
    m_runner = runner;
}

void ConsoleWidget::setCmdFromHistory(const QString& cmd)
{
    if (!cmd.isEmpty()) {
        //m_cmdLine->setText(mHistory.at(newPosition));
        m_cmdLine->setInput(cmd);
    }
    else {
        m_cmdLine->setInput(m_currentInput);
    }
}

void ConsoleWidget::executeScript(const QString& cmd1)
{
	appendScript(QString::fromLatin1("%0 %1").arg(m_cmdLine->prompt()).arg(cmd1));
	m_output->scrollToBottom();

	const QString script = cmd1; // m_cmdLine->text();
	if (script.isEmpty())
		return;
	//m_cmdLine->clear();
    if (m_history) {
        m_history->addCommand(cmd1);
    }
	m_currentInput.clear();

	qInfo() << "Run command" << cmd1;

	//QStringList cmd = script.split(' ');
	/*if (cmd.value(0) == "clear") {
		m_output->clear();
		return;
	}
	if (cmd.value(0) == "dump") {
		if (m_eng) {
			if (cmd.value(1).isEmpty()) {
				dumpValue(m_eng->engine()->globalObject());
			}
			else {
				dumpValue(m_eng->evaluate(cmd.value(1)));
			}
		}
		return;
	}
	if (cmd.value(0) == "load") {
		const QJSValue result = m_eng->evaluateFile(cmd.value(1));
		if (!result.isError() && !result.isUndefined()) {
			appendScriptResult("?", result.toString());
		}
		return;
	}
	*/



	//ConsoleContext cctx(m_output);

	m_cmdOutput.clear();

    if (m_runner) {
        QString ret = m_runner->exec(script);
        if (!ret.isEmpty()) {
            appendScriptResult("?", ret);
        }
    }
//	ccon.con = this;
    /*if (m_trait) {
		QString ret = m_trait->exec(script);
		if (!ret.isEmpty()) {
			appendScriptResult("?", ret);
		}
    }*/
	/*
	else {
		vm::Ast sp(vm::NamespaceRef::global(), &cctx);
		vm::ObjRef ref = sp.parse(script);
		if (ref.isError()) {
			appendError(ref.value<vm::ErrorRef>()->error);
			return;
		}
		QVariant ret = ref->eval(&cctx);
		appendScriptResult("?", ret.toString());
	}
	*/

//	vm::Env::instance()->runCmd(script, &cctx);
//	if (!m_cmdOutput.isEmpty()) {
//	}


//	const QJSValue result = m_eng->evaluate(script);
//	if (!result.isError() && !result.isUndefined()) {
//		appendScriptResult("?", result.toString());
//	}

	// Remember the last few script lines
	//session::commandHistory = mHistory.mid(mHistory.size() - 10);
}

void ConsoleWidget::changeEvent(QEvent *e)
{
	Super::changeEvent(e);

	switch (e->type()) {
	case QEvent::LanguageChange:
		retranslateUi();
		break;
	default:
		break;
	}
}

bool ConsoleWidget::focusNextPrevChild(bool next)
{
	if (m_output->hasFocus()) {
		return Super::focusNextPrevChild(next);
	}
	return false;
}



void ConsoleWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Up && m_history) {
        m_history->moveHistory(-1);
	}
    else if (event->key() == Qt::Key_Down && m_history) {
        m_history->moveHistory(1);
	}
	else if (event->key() == Qt::Key_Tab) {
		onTab();
	}
	else {
		Super::keyPressEvent(event);
	}
//    if (event->key() == Qt::Key_Up) {
//        if (d->historyIndex+1 == d->historian->historyCount())
//            return;
//        QString cmd = d->historian->historyAt(++d->historyIndex);
//        d->commandLine->setInput(cmd);
//    } else if (event->key() == Qt::Key_Down) {
//        if (d->historyIndex == -1) {
//            // nothing to do
//        } else if (d->historyIndex == 0) {
//            d->commandLine->setInput(d->newInput);
//            --d->historyIndex;
//        } else {
//            QString cmd = d->historian->historyAt(--d->historyIndex);
//            d->commandLine->setInput(cmd);
//        }
//    } else if (event->key() == Qt::Key_Tab) {
//        QScriptCompletionTaskInterface *task = 0;
//        task = d->completionProvider->createCompletionTask(
//            d->commandLine->input(), d->commandLine->cursorPosition(),
//            /*frameIndex=*/-1, // current frame
//            QScriptCompletionProviderInterface::ConsoleCommandCompletion);
//        QObject::connect(task, SIGNAL(finished()),
//                         this, SLOT(_q_onCompletionTaskFinished()));
//        task->start();
//    } else {
//        QScriptDebuggerConsoleWidgetInterface::keyPressEvent(event);
//    }


}

void ConsoleWidget::retranslateUi()
{
	setWindowTitle(tr("Console"));
}

void ConsoleWidget::onTab()
{
	QString cmd = m_cmdLine->input();

	int n = cmd.size();
	while (n > 0 && cmd.at(n-1).isLetterOrNumber()) {
		n--;
	}
	QString cmd2 = cmd.left(n);
	QString realp = cmd.mid(n);

	QStringList pp;
	QString pref;
    if (m_runner) {
        pp = m_runner->complete(cmd2, pref);
    }
    /*if (m_trait) {
		pp = m_trait->complete(cmd2, pref);
    }*/
	/*
	else {
		ConsoleContext ccon(m_output);
		//ccon.con = this;
		vm::Ast ctx(vm::NamespaceRef::global(), &ccon);
		vm::ObjRef ret = ctx.parse(cmd, true);
		qInfo() << "Return" << ret->displayName() << ret->dumpAll();
		pref = ctx.remainStr();
		pp = ret->lsm("");
	}
	*/
	if (pp.isEmpty()) {
		m_comp->popup()->hide();
		return;
	}
	m_comModel->setList(pp);

	m_comp->setCompletionPrefix(realp);
	m_cmdLine->editor()->complete(m_comp);
}

void ConsoleWidget::complete(const QString &txt)
{
	int n = txt.size();
	while (n > 0 && txt.at(n-1).isLetterOrNumber()) {
		n--;
	}
	QString cmd2 = txt.left(n);
	QString realp = txt.mid(n);
	if (!realp.isEmpty()) {
		m_comp->setCompletionPrefix(realp);
		return;
	}

    QStringList pp;
    QString pref;
    if (m_runner) {
        pp = m_runner->complete(cmd2, pref);
    }


	if (pp.isEmpty()) {
		m_comp->popup()->hide();
		return;
	}
	m_comModel->setList(pp);
	m_comp->setCompletionPrefix(realp);
	//qInfo() << "complete" << pref;
	//m_comp->setCompletionPrefix(m_cmdLine->input());
	m_cmdLine->editor()->complete(m_comp);
}

QVariant CompModel::data(const QModelIndex &index, int role) const
{
	if (role == Qt::DisplayRole) {
		return data(index, Qt::EditRole);
	}
	if (role == Qt::EditRole) {
		return _rows.at(index.row());
	}
	if (role == Qt::DecorationRole) {
		return QIcon::fromTheme("document-new");
	}
	return QVariant();
}







//void CmdLine::keyPressEvent(QKeyEvent *event)
//{
//	qWarning() << event->key();
//	Super::keyPressEvent(event);
//}

} // namespace ui
} // namespace qx
