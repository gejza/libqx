#include "stacktrace.h"
#include <qx/config.h>

#include <fcntl.h>
//#ifdef Q_OS_UNIX

#include <cxxabi.h>
#include <dlfcn.h>
//#ifndef Q_OS_WIN
#include <QRegularExpression>
#include <QScopedPointer>
#include <unistd.h>
//#include <execinfo.h>
//#endif

//#endif
#define UNW_LOCAL_ONLY
//#include <backtrace.h>
//#include <libunwind.h>
//#include <link.h>

namespace qx {
namespace system {

// Symbol
class BackTrace::Symbol::Data : public QSharedData
{
public:
    QString native;
    QString module;
    QString function;
    QString filename;
    int line = 0;
    const void *ptr = nullptr;
    ::Dl_info dli_;

    static int libbacktrace_full_callback(
        void *data, uintptr_t /*pc*/, const char *filename, int lineno, const char *function)
    {
        BackTrace::Symbol::Data &d = *static_cast<BackTrace::Symbol::Data *>(data);
        if (filename) {
            d.filename = filename;
        }
        if (d.function.isEmpty() && function) {
            d.function = function;
        }
        d.line = lineno;
        return 0;
    }

    static void libbacktrace_syminfo_callback(
        void *data, uintptr_t pc, const char *symname, uintptr_t symval, uintptr_t symsize)
    {
        BackTrace::Symbol::Data &d = *static_cast<BackTrace::Symbol::Data *>(data);
        if (d.function.isEmpty() && symname) {
            d.function = symname;
        }
    }

    static void libbacktrace_error_callback(void * /*data*/,
                                            const char * /*msg*/,
                                            int /*errnum*/) noexcept
    {
        // Do nothing, just return.
    }
};

BackTrace::Symbol::Symbol()
    : d(new Symbol::Data)
{}

BackTrace::Symbol::Symbol(const Symbol &rhs)
    : d{rhs.d}
{}

BackTrace::Symbol &BackTrace::Symbol::operator=(const Symbol &rhs)
{
    if (this != &rhs)
        d.operator=(rhs.d);
    return *this;
}

BackTrace::Symbol::~Symbol() {}

QString BackTrace::Symbol::function() const
{
    /*if (d->function.isEmpty()) {
        if (!::dladdr(const_cast<void *>(d->ptr),
                      &d->dli_)) { // `dladdr` on Solaris accepts nonconst addresses
            d->dli_.dli_fname = 0;
        }
        if (d->dli_.dli_fname) {
            d->module = QString::fromLatin1(d->dli_.dli_fname);
        }
        if (d->dli_.dli_sname) {
            d->function = QString::fromLatin1(d->dli_.dli_sname);
        }
    }
    if (d->function.isEmpty()) {
        ::backtrace_state *state = ::backtrace_create_state(d->dli_.dli_fname
                                                                ? d->dli_.dli_fname
                                                                : d->module.toLatin1().constData(),
                                                            0,
                                                            Data::libbacktrace_error_callback,
                                                            0);
        if (state) {
            ::backtrace_pcinfo(state,
                               reinterpret_cast<uintptr_t>(d->ptr),
                               Data::libbacktrace_full_callback,
                               Data::libbacktrace_error_callback,
                               d.data())
                || ::backtrace_syminfo(state,
                                       reinterpret_cast<uintptr_t>(d->ptr),
                                       Data::libbacktrace_syminfo_callback,
                                       Data::libbacktrace_error_callback,
                                       d.data());
        }
    }*/
    return d->function;
}

QString BackTrace::Symbol::module() const
{
    return d->module;
}

QString BackTrace::Symbol::source() const
{
    if (!d->filename.isEmpty()) {
        return d->filename + ":" + QString::number(d->line);
    }
    return d->filename;
}

QString BackTrace::Symbol::toString() const
{
    if (!d->function.isEmpty()) {
        return QString("%1: %2 (%3)").arg(d->module).arg(d->function).arg(source());
    } else {
        return d->native;
    }
}

// Backtrace
class BackTrace::Data : public QSharedData
{
public:
    //using ListType = QVector<void*>;
    //ListType addr;
    QList<Symbol> symbols;
    Options options;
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

BackTrace::Iterator BackTrace::begin() const
{
    return _d->symbols.begin();
}

BackTrace::Iterator BackTrace::end() const
{
    return _d->symbols.end();
}

BackTrace::Iterator BackTrace::find(const QString &fnc) const
{
    /*return std::find_if(_d->symbols.rbegin(), _d->symbols.rend(), [&](const auto &s) {
        return s.function().contains(fnc);
    });*/
    //auto result = std::ranges::find_if(_d->symbols | std::views::reverse,
    //                                   [&](const auto& s) { return s.function().contains(fnc); });
    //return result.
    auto it2 = begin();
    auto it = it2;
    while (it != end()) {
        if (it->function().contains(fnc)) {
            it2 = it;
        }
        ++it;
    }
    return it2;
}

/*QString BackTrace::addrAt(int index) const
{
    return symbols(_d->addr.constData()+index, 1).first();
}

size_t BackTrace::size() const
{
    return _d->addr.size();
}*/

BackTrace BackTrace::pick(int offset, Options options)
{
    BackTrace bt;
    bt._d->options = options;
#if Backtrace_FOUND
    // The results of backtrace_symbols looks like this:
    //    /lib/libc.so.6(__libc_start_main+0xf3) [0x4a937413]
    void* buff[30];
    int n = ::backtrace(buff, 30);
    if (offset < n) {
        bt._d->symbols = symbols(buff + offset, n - offset, options);
    }
#endif
    return bt;
}

QList<BackTrace::Symbol> BackTrace::symbols(void *const *ptr, int size, Options options)
{
    QList<BackTrace::Symbol> syms;
#if Backtrace_FOUND
    QScopedPointer<char*, QScopedPointerPodDeleter> strings(::backtrace_symbols(ptr, size));
    for (int i=0;i < size;++i) {
        syms << decodeSymbol(ptr[i], QString::fromLatin1(strings.data()[i]), options);
    }
#endif
    return syms;
}

BackTrace::Symbol BackTrace::decodeSymbol(const void *ptr, const QString &sym, Options options)
{
    Symbol ret;
    ret.d->native = sym;
    ret.d->ptr = ptr;
    //qInfo() << "Decode" << sym;
    static const QRegularExpression rx1(
        qsl(R"(^(?:[^(]*/)?([^(/]+)\(([^+]*)(?:[\+[a-f0-9x]*)?\) \[[a-f0-9x]*\]$)"));
    QRegularExpressionMatch m = rx1.match(sym);
    if (m.hasMatch()) {
        ret.d->module = m.captured(1);
        ret.d->function = m.captured(2);
    } else {
        static const QRegularExpression rx2(qsl(R"(^\d+\s+(\S+)\s+[0-9a-fx]+\s+(\S+))"));
        m = rx2.match(sym);
        if (m.hasMatch()) {
            ret.d->module = m.captured(1);
            ret.d->function = m.captured(2);
        }
    }

    // skip the trace from QtCore that are because of the qDebug itself
    //if (!numberPrinted && library.contains(QLatin1String("Qt5Core"))
    //   && (function.isEmpty() || function.contains(QLatin1String("Message"), Qt::CaseInsensitive)
    //        || function.contains(QLatin1String("QDebug")))) {
    //    continue;
    //}
    if (options.testFlag(Demangle) && ret.d->function.startsWith(QLatin1String("_Z"))) {
        ret.d->function = demangle(ret.d->function, options.testFlag(CleanFunc));
    }
    return ret;
}

QString BackTrace::demangle(QStringView sym, bool clean)
{
    QScopedPointer<char, QScopedPointerPodDeleter> demangled(
        abi::__cxa_demangle(sym.toLatin1().constData(), 0, 0, 0));
    if (demangled) {
        if (clean) {
            return QString::fromLatin1(cleanupFuncinfo(demangled.data()));
        }
        return QString::fromLatin1(demangled.data());
    }
    return sym.toString();
}

void BackTrace::dumpToFile(const char *filename)
{
#if 0
    const int fd = ::open(filename,
                          O_CREAT | O_WRONLY | O_TRUNC,
#if defined(S_IWUSR) && defined(S_IRUSR) // Workarounds for some Android OSes
                          S_IWUSR | S_IRUSR
#elif defined(S_IWRITE) && defined(S_IREAD)
                          S_IWRITE | S_IREAD
#else
                          0
#endif
    );

    /*
    void *buff[200];
    int n = ::backtrace(buff, 199);
    if (n) {
        ::backtrace_symbols_fd(buff, n, STDERR_FILENO);
        if (fd != -1) {
            ::backtrace_symbols_fd(buff, n, fd);
        }
    }*/

    unw_context_t context;
    unw_cursor_t cursor;
    unw_getcontext(&context);
    unw_init_local(&cursor, &context);
    unw_word_t pc, sp;
    do {
        unw_get_reg(&cursor, UNW_REG_IP, &pc);
        unw_get_reg(&cursor, UNW_REG_SP, &sp);
        // /lib/libc.so.6(__libc_start_main+0xf3) [0x4a937413]
        //printf("pc=0x%016zx sp=0x%016zx", (size_t) pc, (size_t) sp);
        ::Dl_info info = {};
        struct link_map *lm = NULL;
        if (::dladdr1((void *) pc, &info, (void **) &lm, RTLD_DL_LINKMAP)) {
            dprintf(fd,
                    "%s(%s+0x%lx) [%p]\n",
                    info.dli_fname,
                    info.dli_sname ? info.dli_sname : "",
                    pc - (lm->l_addr),
                    (void *) pc);
            fprintf(stderr,
                    "%s(%s+0x%lx) [%p]\n",
                    info.dli_fname,
                    info.dli_sname ? info.dli_sname : "",
                    pc - (lm->l_addr),
                    (void *) pc);
        }
    } while (unw_step(&cursor) > 0);

    ::close(fd);
#endif
}

QByteArray BackTrace::cleanupFuncinfo(QByteArray info)
{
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

QDebug operator<<(QDebug dbg, const qx::system::BackTrace::Symbol &sym)
{
    QDebugStateSaver saver(dbg);
    if (!sym.function().isEmpty()) {
        dbg.nospace() << sym.module() << ":" << sym.function();
    } else {
        dbg.nospace() << sym.toString();
    }
    return dbg;
}
