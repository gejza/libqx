#ifndef QX_SYSTEM_BACKTRACE_H
#define QX_SYSTEM_BACKTRACE_H

#if STD_STACKTRACE_ENABLED
#include <stacktrace>
#else
#include <QSharedDataPointer>
#include "../libqx_global.h"

#include <QStringList>
#include <ranges>
#endif

namespace qx {
namespace system {

#if STD_STACKTRACE_ENABLED
using BackTrace = ::std::stacktrace;
#else

class LIBQX_EXPORT BackTrace
{
public:
    enum Option {
        NoOption = 0,
        SkipEmpty = 1 << 0,
        Demangle = 1 << 1,
        CleanFunc = 1 << 2,
    };
    Q_DECLARE_FLAGS(Options, Option)

    class Symbol
    {
    public:
        Symbol();
        Symbol(const Symbol &);
        Symbol &operator=(const Symbol &);
        ~Symbol();

        QString function() const;
        QString module() const;
        QString source() const;
        QString toString() const;

        friend class BackTrace;

    private:
        class Data;
        mutable QExplicitlySharedDataPointer<Data> d;
    };

    /*struct Iterator
    {
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = int;
        using pointer = int *;   // or also value_type*
        using reference = int &; // or also value_type&
    };*/
    using Iterator = QList<Symbol>::const_iterator;
    struct Range
    {
        Iterator _b;
        Iterator _e;
        auto begin() { return _b; }
        auto end() { return _e; }
    };

    //using Iterator = std::random_access_iterator<>;
    BackTrace();
    BackTrace(const BackTrace &);
    BackTrace &operator=(const BackTrace &);
    ~BackTrace();

    Iterator begin() const;
    Iterator end() const;
    Iterator find(const QString &fnc) const;
    Range tofunc(const QString &fnc) const
    {
        Range r;
        r._b = find(fnc) + 1;
        r._e = end();
        //if (r._b == r._e) {
        //    r._b = begin();
        //}
        return r;
    }
    /*auto toNoClean() const
    {
        return QList<Symbol>(begin(), end())
               | std::views::filter([](auto n) { return n.function().isEmpty(); });
    }*/
    /*QString addrAt(int index) const;
    size_t size() const;*/

    static BackTrace pick(int offset = 0, Options options = Demangle);

    static Symbol decodeSymbol(const QString &sym, Options options = NoOption)
    {
        return decodeSymbol(nullptr, sym, options);
    }

    static Symbol decodeSymbol(const void *ptr, const QString &sym, Options options = NoOption);

    static QString demangle(QStringView sym, bool clean);

    static void dumpToFile(const char *fn);

protected:
    static QList<Symbol> symbols(void *const *ptr, int size, Options options = NoOption);
    static QByteArray cleanupFuncinfo(QByteArray info);
private:
    class Data;
    QExplicitlySharedDataPointer<Data> _d;
};

//static_assert(decltype(BackTrace::begin) == int);

#endif

} // namespace system
} // namespace qx

LIBQX_EXPORT QDebug operator<<(QDebug dbg, const qx::system::BackTrace::Symbol &sym);

#endif // QX_SYSTEM_BACKTRACE_H
