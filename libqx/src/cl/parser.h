#ifndef QX_CL_PARSER_H
#define QX_CL_PARSER_H


#include "../libqx_global.h"

#include <QStringList>
#include <QCoreApplication>

namespace qx {
namespace cl {

class OptionsDescription;

enum class ParseMode {
	GlobalOpts,
	FilterOpts,
};

QStringList LIBQX_EXPORT parse_cmdl(OptionsDescription& desc, ParseMode mode, const QStringList& opts);

} // namespace cl
} // namespace qx

#endif // QX_CL_PARSER_H
