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
	void addCommand(Command* cmd) {m_cmds << cmd;}
	Command* findCommand(const QString& name);

	Command* parse(const QStringList& args);
private:
	QList<Command*> m_cmds;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_CMDS_H
