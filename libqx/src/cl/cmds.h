#ifndef QX_CL_CMDS_H
#define QX_CL_CMDS_H

#include "optionsdescription.h"

#include <QList>
#include <QCoreApplication>
#include <QStringList>

namespace qx {
namespace cl {

class Command;

class LIBQX_EXPORT CmdList
{
public:
	CmdList(const QString& name, OptionsDescription* parent);
	void addCommand(Command* cmd);
	void addCommand(const QString& name, const QString& desc, std::function<void()> fnc);
	Command* findCommand(const QString& name) const;
	QString helpText(int longest_option) const;
private:
	QString m_name;
	OptionsDescription* m_parent = nullptr;
	QList<Command*> m_cmds;
};

class LIBQX_EXPORT Cmds : public OptionsDescription
{
	Q_DECLARE_TR_FUNCTIONS(Cmds)
public:
	Cmds();

	CmdList* addList(const QString& name);

	Q_DECL_DEPRECATED void addCommand(Command* cmd);
	Command* findCommand(const QString& name) const;

	Command* parse(const QStringList& args);
	Command* process(const QStringList& args);
	Command* process();

	void showVersion();
	void showHelp();
	QString helpText() const;
private:
	QList<CmdList*> m_clist;
	CmdList* m_defList = nullptr;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_CMDS_H
