#ifndef QX_CL_COMMAND_H
#define QX_CL_COMMAND_H

#include "cmdargs.h"

#include <QString>

namespace qx {
namespace cl {

class LIBQX_EXPORT Command : public CmdArgs
{
public:
	Command(const QString& name);
	virtual ~Command() = default;

	QString name() const {return m_name;}

	virtual void exec();
private:
	QString m_name;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_COMMAND_H
