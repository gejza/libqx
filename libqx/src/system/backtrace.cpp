#include "backtrace.h"

#ifdef Q_OS_UNIX

#include <cxxabi.h>
#ifndef Q_OS_WIN
#include <QRegularExpression>
#include <QScopedPointer>
#include <execinfo.h>
#endif

#endif

namespace qx {
namespace system {

class BackTrace::Data : public QSharedData
{
public:
    using ListType = QVector<void*>;
    ListType addr;
};

BackTrace::BackTrace() : _d(new Data)
{

}

BackTrace::BackTrace(const BackTrace &rhs)
    : _d{rhs._d}
{

}

BackTrace &BackTrace::operator=(const BackTrace &rhs)
{
    if (this != &rhs)
        _d.operator=(rhs._d);
    return *this;
}

BackTrace::~BackTrace()
{

}

QString BackTrace::addrAt(int index) const
{
    return symbols(_d->addr.constData()+index, 1).first();
}

size_t BackTrace::size() const
{
    return _d->addr.size();
}

BackTrace BackTrace::pick(int offset)
{
    BackTrace bt;
#ifdef Q_OS_UNIX
    // The results of backtrace_symbols looks like this:
    //    /lib/libc.so.6(__libc_start_main+0xf3) [0x4a937413]
    void* buff[30];
    int n = ::backtrace(buff, 30);
    if (offset < n) {
        bt._d->addr = Data::ListType(buff+offset, buff+n);
    }
#endif
    return bt;
}

QStringList BackTrace::symbols(void* const* ptr, int size)
{
    QStringList names;
#ifdef Q_OS_UNIX
    QScopedPointer<char*, QScopedPointerPodDeleter> strings(::backtrace_symbols(ptr, size));
    for (int i=0;i < size;++i) {
        names << decodeSymbol(QString::fromLatin1(strings.data()[i])).function;
    }
#endif
    return names;

/*
    QRegularExpressionMatch m = rx.match(trace);
    if (m.hasMatch()) {
        QString library = m.captured(1);
        QString function = m.captured(2);
        // skip the trace from QtCore that are because of the qDebug itself
        if (!numberPrinted && library.contains(QLatin1String("Qt5Core"))
            && (function.isEmpty() || function.contains(QLatin1String("Message"), Qt::CaseInsensitive)
                || function.contains(QLatin1String("QDebug")))) {
            continue;
        }
        if (function.startsWith(QLatin1String("_Z"))) {
            QScopedPointer<char, QScopedPointerPodDeleter> demangled(
                abi::__cxa_demangle(function.toUtf8(), 0, 0, 0));
            if (demangled)
                function = QString::fromUtf8(qCleanupFuncinfo(demangled.data()));
        }
        if (function.isEmpty()) {
            result.append(QLatin1Char('?') + library + QLatin1Char('?'));
        } else {
            result.append(function);
        }
    } else {
        if (numberPrinted == 0) {
            // innermost, unknown frames are usually the logging framework itself
            continue;
        }
        result.append(QStringLiteral("???"));
    }
    numberPrinted++;
*/
}

BackTrace::Symbol BackTrace::decodeSymbol(const QString &sym)
{
    Symbol ret;
    //qInfo() << "Decode" << sym;
    static const QRegularExpression rx1(
        qsl(R"(^(?:[^(]*/)?([^(/]+)\(([^+]*)(?:[\+[a-f0-9x]*)?\) \[[a-f0-9x]*\]$)"));
    QRegularExpressionMatch m = rx1.match(sym);
    if (m.hasMatch()) {
        ret.module = m.captured(1);
        ret.function = m.captured(2);
    } else {
        static const QRegularExpression rx2(qsl(R"(^\d+\s+(\S+)\s+[0-9a-fx]+\s+(\S+))"));
        m = rx2.match(sym);
        if (m.hasMatch()) {
            ret.module = m.captured(1);
            ret.function = m.captured(2);
        }
    }

    // skip the trace from QtCore that are because of the qDebug itself
    //if (!numberPrinted && library.contains(QLatin1String("Qt5Core"))
    //   && (function.isEmpty() || function.contains(QLatin1String("Message"), Qt::CaseInsensitive)
    //        || function.contains(QLatin1String("QDebug")))) {
    //    continue;
    //}
    if (ret.function.startsWith(QLatin1String("_Z"))) {
        QScopedPointer<char, QScopedPointerPodDeleter> demangled(
            abi::__cxa_demangle(ret.function.toUtf8(), 0, 0, 0));
        if (demangled) {
            ret.function = QString::fromUtf8(cleanupFuncinfo(demangled.data()));
        }
    }
    if (ret.function.isEmpty()) {
        ret.function = (QLatin1Char('?') + ret.module + QLatin1Char('?'));
    }

    return ret;
}

QByteArray BackTrace::cleanupFuncinfo(QByteArray info) {
    // Strip the function info down to the base function name
    // note that this throws away the template definitions,
    // the parameter types (overloads) and any const/volatile qualifiers.
    if (info.isEmpty())
        return info;
    int pos;
    // Skip trailing [with XXX] for templates (gcc), but make
    // sure to not affect Objective-C message names.
    pos = info.size() - 1;
    if (info.endsWith(']') && !(info.startsWith('+') || info.startsWith('-'))) {
        while (--pos) {
            if (info.at(pos) == '[')
                info.truncate(pos);
        }
    }
    // operator names with '(', ')', '<', '>' in it
    static const char operator_call[] = "operator()";
    static const char operator_lessThan[] = "operator<";
    static const char operator_greaterThan[] = "operator>";
    static const char operator_lessThanEqual[] = "operator<=";
    static const char operator_greaterThanEqual[] = "operator>=";
    // canonize operator names
    info.replace("operator ", "operator");
    // remove argument list
    forever {
        int parencount = 0;
        pos = info.lastIndexOf(')');
        if (pos == -1) {
            // Don't know how to parse this function name
            return info;
        }
        // find the beginning of the argument list
        --pos;
        ++parencount;
        while (pos && parencount) {
            if (info.at(pos) == ')')
                ++parencount;
            else if (info.at(pos) == '(')
                --parencount;
            --pos;
        }
        if (parencount != 0)
            return info;
        info.truncate(++pos);
        if (info.at(pos - 1) == ')') {
            if (info.indexOf(operator_call) == pos - (int)strlen(operator_call))
                break;
            // this function returns a pointer to a function
            // and we matched the arguments of the return type's parameter list
            // try again
            info.remove(0, info.indexOf('('));
            info.chop(1);
            continue;
        } else {
            break;
        }
    }
    // find the beginning of the function name
    int parencount = 0;
    int templatecount = 0;
    --pos;
    // make sure special characters in operator names are kept
    if (pos > -1) {
        switch (info.at(pos)) {
        case ')':
            if (info.indexOf(operator_call) == pos - (int)strlen(operator_call) + 1)
                pos -= 2;
            break;
        case '<':
            if (info.indexOf(operator_lessThan) == pos - (int)strlen(operator_lessThan) + 1)
                --pos;
            break;
        case '>':
            if (info.indexOf(operator_greaterThan) == pos - (int)strlen(operator_greaterThan) + 1)
                --pos;
            break;
        case '=': {
            int operatorLength = (int)strlen(operator_lessThanEqual);
            if (info.indexOf(operator_lessThanEqual) == pos - operatorLength + 1)
                pos -= 2;
            else if (info.indexOf(operator_greaterThanEqual) == pos - operatorLength + 1)
                pos -= 2;
            break;
        }
        default:
            break;
        }
    }
    while (pos > -1) {
        if (parencount < 0 || templatecount < 0)
            return info;
        char c = info.at(pos);
        if (c == ')')
            ++parencount;
        else if (c == '(')
            --parencount;
        else if (c == '>')
            ++templatecount;
        else if (c == '<')
            --templatecount;
        else if (c == ' ' && templatecount == 0 && parencount == 0)
            break;
        --pos;
    }
    info = info.mid(pos + 1);
    // remove trailing '*', '&' that are part of the return argument
    while ((info.at(0) == '*')
           || (info.at(0) == '&'))
        info = info.mid(1);
    // we have the full function name now.
    // clean up the templates
    while ((pos = info.lastIndexOf('>')) != -1) {
        if (!info.contains('<'))
            break;
        // find the matching close
        int end = pos;
        templatecount = 1;
        --pos;
        while (pos && templatecount) {
            char c = info.at(pos);
            if (c == '>')
                ++templatecount;
            else if (c == '<')
                --templatecount;
            --pos;
        }
        ++pos;
        info.remove(pos, end - pos + 1);
    }
    return info;
}

} // namespace system
} // namespace qx
