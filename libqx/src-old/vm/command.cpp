#include "command.h"

#include <QVariant>

namespace qx {
namespace vm {

QVariant Command::eval(Context *ctx)
{
	return execfnc(QStringList(), ctx);
}



} // namespace vm
} // namespace qx
