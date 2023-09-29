#include "scriptmodule.h"

#include <QCoreApplication>
//#include <QInputDialog>
#include <QJSValueIterator>
//#include <QMessageBox>

namespace qx {
namespace vm {
Q_LOGGING_CATEGORY(logJs, "qx.vm.js", QtInfoMsg)

ScriptModule::ScriptModule(QObject *parent)
	: Super(parent)
{

}

QString ScriptModule::version() const
{
	return QCoreApplication::applicationVersion();
}

QString ScriptModule::platform() const
{
#if defined(Q_OS_WIN)
	return QStringLiteral("windows");
#elif defined(Q_OS_MAC)
	return QStringLiteral("macos");
#elif defined(Q_OS_LINUX)
	return QStringLiteral("linux");
#else
	return QStringLiteral("unix");
#endif
}

QString ScriptModule::arch() const
{
#if defined(Q_PROCESSOR_X86_64)
	return QStringLiteral("x64");
#elif defined(Q_PROCESSOR_X86)
	return QStringLiteral("x86");
#else
	return QStringLiteral("unknown");
#endif
}

//void ScriptModule::alert(const QString &text, const QString &title) const
//{
//	QMessageBox::warning(Application::instance()->activeWindow(), title, text);
//}

//bool ScriptModule::confirm(const QString &text, const QString &title) const
//{
//	return QMessageBox::question(Application::instance()->activeWindow(), title, text) == QMessageBox::Yes;
//}

//QString ScriptModule::prompt(const QString &label, const QString &text, const QString &title) const
//{
//	return QInputDialog::getText(Application::instance()->activeWindow(), title, label, QLineEdit::Normal, text);
//}

void ScriptModule::log(const QString &text) const
{
	jsInfo() << text;
}

void ScriptModule::warn(const QString &text, QJSValue activated)
{
	Q_UNUSED(activated)
	jsWarning() << text;
}

} // namespace vm
} // namespace qx
