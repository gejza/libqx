#include "assert.h"

#include <QString>

namespace qx {

QString MessageContext::toString(bool only_src) const {
    if (only_src || !category) {
        return QString("%1:%2:%3").arg(file).arg(line).arg(function);
    }
    return QString("%1(%2)").arg(category).arg(toString(true));
}

QMessageLogger MessageContext::logger() const {
    return QMessageLogger(file, line, function);
}

} // namespace qx
