#ifndef QX_CL_PARSER_H
#define QX_CL_PARSER_H


#include "../libqx_global.h"

#include <QStringList>
#include <QCoreApplication>

namespace qx {
namespace cl {

class OptionsDescription;

class LIBQX_EXPORT Parser
{
	Q_DECLARE_TR_FUNCTIONS(Parser)
public:
	Parser(const QStringList& opts);
	static int parse(OptionsDescription& desc, const QStringList& opts, int from = 0);
};

} // namespace cl
} // namespace qx

#endif // QX_CL_PARSER_H
