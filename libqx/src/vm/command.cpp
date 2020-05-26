#include "command.h"

#include <QVariant>

namespace qx {
namespace vm {

QVariant Command::exec(const QStringList &args)
{
	return execfnc(args);
}



} // namespace vm
} // namespace qx
