#ifndef QX_CL_COMMAND_H
#define QX_CL_COMMAND_H

#include "cmdargs.h"

#include <functional>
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

template<typename... Params>
class CommandArg0 : public qx::cl::Command
{
	using Super = qx::cl::Command;
public:
	using Func = std::function<void()>;
	CommandArg0(const QString& name, Func func)
	        : Super(name), m_func(func) {
	}
	void exec() Q_DECL_OVERRIDE
	{
		m_func();
	}
	Func m_func;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_COMMAND_H
