#ifndef QX_CL_CMDARGS_H
#define QX_CL_CMDARGS_H

#include "optionsdescription.h"

namespace qx {
namespace cl {

class LIBQX_EXPORT CmdArgs : public OptionsDescription
{
public:
	CmdArgs();
	int parse(const QStringList& args);

	int process(const QStringList& args);
};

} // namespace cl
} // namespace qx

#endif // QX_CL_CMDARGS_H
