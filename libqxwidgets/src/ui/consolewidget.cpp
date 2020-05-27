#include "consolewidget.h"

#include <qx/scriptengine.h>
#include <qx/scriptmodule.h>

#include <QBoxLayout>
#include <QElapsedTimer>
#include <QJSEngine>
#include <QJSValue>
#include <QJSValueIterator>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QShortcut>
#include <QTextStream>

#include <qx/vm/env.h>

namespace qx {
namespace ui {

ConsoleWidget::ConsoleWidget(QWidget *parent)
	: Super(parent), m_outStr(&m_cmdOutput)
{


	m_output = new QPlainTextEdit(this);
	m_cmdLine = new CmdLine(this);
	setObjectName(QLatin1String("ConsoleDock"));

	QVBoxLayout *layout = new QVBoxLayout(this);
	layout->setMargin(0);
	layout->setSpacing(0);

	m_output->setReadOnly(true);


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

	QPalette p = m_output->palette();
	p.setColor(QPalette::Base, Qt::black);
	p.setColor(QPalette::Text, Qt::lightGray);
	//palette.setColor(QPalette::Active, QPalette::Base, QColor("#000000"));
	//palette.setColor(QPalette::Inactive, QPalette::Base, QColor("#111111"));
	m_output->setPalette(p);
	//mLineEdit->setPalette(p);
	m_cmdLine->setPalette(p);
	m_cmdLine->setFont(f);

	//m_cmdLine->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
//	m_cmdLine->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
//	m_cmdLine->setFrameStyle(QFrame::NoFrame);
//	m_cmdLine->setLineWrapMode(QPlainTextEdit::WidgetWidth);


	//m_cmdLine->setFixedHeight(50);
	m_output->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);
	m_cmdLine->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);

	m_output->setFrameStyle(QFrame::NoFrame);
	m_output->setWordWrapMode(QTextOption::NoWrap);
	m_output->setFont(f);

	//m_cmdLine->installEventFilter(this);

	m_cmdLine->setClearButtonEnabled(true);
	connect(m_cmdLine, &QLineEdit::returnPressed,
			this, &ConsoleWidget::executeScript);

	auto previousShortcut = new QShortcut(Qt::Key_Up, m_cmdLine, nullptr, nullptr, Qt::WidgetShortcut);
	connect(previousShortcut, &QShortcut::activated, [this] { moveHistory(-1); });

	auto nextShortcut = new QShortcut(Qt::Key_Down, m_cmdLine, nullptr, nullptr, Qt::WidgetShortcut);
	connect(nextShortcut, &QShortcut::activated, [this] { moveHistory(1); });

	layout->addWidget(m_output);
	layout->addWidget(m_cmdLine);

//    auto& logger = LoggingInterface::instance();
//    connect(&logger, &LoggingInterface::info, this, &ConsoleDock::appendInfo);
//    connect(&logger, &LoggingInterface::warning, this, &ConsoleDock::appendWarning);
//    connect(&logger, &LoggingInterface::error, this, &ConsoleDock::appendError);

	//mHistory = session::commandHistory;
	mHistoryPosition = mHistory.size();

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

void ConsoleWidget::setEngine(ScriptEngine *eng)
{
	Q_UNUSED(eng)
	//m_eng = eng;
	//eng->registerObject("con", this);
	//connect(eng->module(), &ScriptModule::error, this, &qx::ui::ConsoleWidget::appendError);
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
	m_output->appendHtml(QLatin1String("<pre style='color:lightgreen'>&gt; ") + str.toHtmlEscaped() +
							   QLatin1String("</pre>"));
}

void ConsoleWidget::appendScriptResult(const QString &tempName, const QString &result)
{
	m_output->appendHtml(QLatin1String("<pre><span style='color:gray'>") + tempName.toHtmlEscaped() +
							   QLatin1String("&nbsp;=&nbsp;</span>") + result.toHtmlEscaped() +
						 QLatin1String("</pre>"));
}

class HtmlFormater : public QTextStream
{
public:
	HtmlFormater(QString* out) : QTextStream(out) {}
	void finishSpan() {
		while (span_cnt) {
			*this << "</span>";
			span_cnt--;
		}
	}
	HtmlFormater& setColor(const QColor& c) {
		finishSpan();
		*this << "<span style='color:" << c.name() << "'>";
		span_cnt++;
		return *this;
	}
private:
	uint span_cnt = 0;
};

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

void ConsoleWidget::executeScript()
{
	const QString script = m_cmdLine->text();
	if (script.isEmpty())
		return;
	m_cmdLine->clear();
	mHistory.append(script);
	mHistoryPosition = mHistory.size();

	QStringList cmd = script.split(' ');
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

	appendScript(script);

	m_cmdOutput.clear();
	vm::Env::instance()->runCmd(script, this);
	if (!m_cmdOutput.isEmpty()) {
		appendScriptResult("?", m_cmdOutput);
	}
//	const QJSValue result = m_eng->evaluate(script);
//	if (!result.isError() && !result.isUndefined()) {
//		appendScriptResult("?", result.toString());
//	}

	// Remember the last few script lines
	//session::commandHistory = mHistory.mid(mHistory.size() - 10);
}

void ConsoleWidget::moveHistory(int direction)
{
	int newPosition = qBound(0, mHistoryPosition + direction, mHistory.size());
	if (newPosition == mHistoryPosition)
		return;

	if (newPosition < mHistory.size()) {
		//m_cmdLine->setText(mHistory.at(newPosition));
	}
	else
		m_cmdLine->clear();

	mHistoryPosition = newPosition;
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

bool ConsoleWidget::eventFilter(QObject *obj, QEvent *event)
{
	if (event->type() == QEvent::KeyPress) {
		QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
		qInfo("Ate key press %d", keyEvent->key());
		//return true;
	} //else {
		// standard event processing
		return QObject::eventFilter(obj, event);
	//}
}

void ConsoleWidget::retranslateUi()
{
	setWindowTitle(tr("Console"));
	m_cmdLine->setPlaceholderText(tr("Execute script"));
}

void CmdLine::keyPressEvent(QKeyEvent *event)
{
	qWarning() << event->key();
	Super::keyPressEvent(event);
}

} // namespace ui
} // namespace qx
