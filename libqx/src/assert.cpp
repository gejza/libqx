#include "assert.h"

#include <QString>
#include <atomic>
#include <iostream>

namespace qx {

static AssertHandler _assert_handler;

QString MessageContext::toString(bool only_src) const {
    if (only_src || !category) {
        return QString("%1:%2:%3").arg(file).arg(line).arg(function);
    }
    return QString("%1(%2)").arg(category).arg(toString(true));
}

QMessageLogger MessageContext::logger() const {
    return QMessageLogger(file, line, function, category);
}

QString Assert::toString(bool full) const
{
    QString r;
    if (full) {
        r.append(context.toString());
    }
    r.append(QString("Assert %1").arg(cond));
    r.append(" failed. (");
    r.append(msgs.join(','));
    r.append(")");
    return r;
}

void _assert_v(const Assert& data)
{
    static std::atomic_bool inasr = false;
    if (inasr) {
        std::cerr << data.toString(true).toStdString() << std::endl;
        return;
    }
    inasr = true;
    if (_assert_handler) {
        data.context.logger().warning() << data;
        _assert_handler(data);
    }
    else {
        data.context.logger().critical() << data;
    }
    inasr = false;
    if (!data.canContinue) {
        std::abort();
    }
}

AssertHandler setAssertHandler(AssertHandler&& fnc)
{
    auto old = _assert_handler;
    _assert_handler = std::move(fnc);
    return old;
}

} // namespace qx

QDebug operator<<(QDebug dbg, const qx::MessageContext &ctx)
{
    QDebugStateSaver saver(dbg);
    dbg.nospace() << ctx.file << ":" << ctx.line << ":" << ctx.function;
    if (ctx.category) {
        dbg << ctx.category;
    }
    return dbg;
}

QDebug operator<<(QDebug dbg, const qx::Assert &a)
{
    QDebugStateSaver saver(dbg);
    dbg.nospace() << a.context << ":Condition(" << a.cond << ") failed.";
    dbg << a.msgs;
    return dbg;
}

