#ifndef QX_CL_CMDS_H
#define QX_CL_CMDS_H

#include "optionsdescription.h"

#include <QList>
#include <QCoreApplication>

class QStringList;

namespace qx {
namespace cl {

class Command;

class LIBQX_EXPORT Cmds : public OptionsDescription
{
	Q_DECLARE_TR_FUNCTIONS(Cmds)
public:
	Cmds();

	void addCmd(const QString& name, const QString& desc, std::function<void()> fnc);

	void addCommand(Command* cmd);
	Command* findCommand(const QString& name);

	Command* parse(const QStringList& args);
	Command* process(const QStringList& args);
	Command* process();

	void showVersion();
	void showHelp();
	QString helpText() const;
private:
	QList<Command*> m_cmds;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_CMDS_H
