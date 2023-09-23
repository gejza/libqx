#ifndef QX_SYSTEM_BACKTRACE_H
#define QX_SYSTEM_BACKTRACE_H

#include "../libqx_global.h"
#include <Qt>
#include <QSharedDataPointer>

#include <QStringList>

namespace qx {
namespace system {

class LIBQX_EXPORT BackTrace
{
public:
/*    class const_iterator {
        using T = void*;
        //friend class QList<T>;
        //friend class iterator;
        const T *i = nullptr;
#ifdef QT_STRICT_QLIST_ITERATORS
        inline constexpr explicit const_iterator(const T *n) : i(n) {}
#endif

    public:
        using difference_type = qsizetype;
        using value_type = T;
        // libstdc++ shipped with gcc < 11 does not have a fix for defect LWG 3346
#if __cplusplus >= 202002L && (!defined(_GLIBCXX_RELEASE) || _GLIBCXX_RELEASE >= 11)
        using iterator_concept = std::contiguous_iterator_tag;
        using element_type = const value_type;
#endif
        using iterator_category = std::random_access_iterator_tag;
        using pointer = const T *;
        using reference = const T &;

        inline constexpr const_iterator() = default;
#ifndef QT_STRICT_QLIST_ITERATORS
        inline constexpr explicit const_iterator(const T *n) : i(n) {}
#endif
        inline const T &operator*() const { return *i; }
        inline const T *operator->() const { return i; }
        inline const T &operator[](qsizetype j) const { return *(i + j); }
        inline constexpr bool operator==(const_iterator o) const { return i == o.i; }
        inline constexpr bool operator!=(const_iterator o) const { return i != o.i; }
        inline constexpr bool operator<(const_iterator other) const { return i < other.i; }
        inline constexpr bool operator<=(const_iterator other) const { return i <= other.i; }
        inline constexpr bool operator>(const_iterator other) const { return i > other.i; }
        inline constexpr bool operator>=(const_iterator other) const { return i >= other.i; }
        inline constexpr bool operator==(pointer p) const { return i == p; }
        inline constexpr bool operator!=(pointer p) const { return i != p; }
        inline const_iterator &operator++() { ++i; return *this; }
        inline const_iterator operator++(int) { auto copy = *this; ++*this; return copy; }
        inline const_iterator &operator--() { --i; return *this; }
        inline const_iterator operator--(int) { auto copy = *this; --*this; return copy; }
        inline qsizetype operator-(const_iterator j) const { return i - j.i; }
        inline const_iterator &operator+=(qsizetype j) { i += j; return *this; }
        inline const_iterator &operator-=(qsizetype j) { i -= j; return *this; }
        inline const_iterator operator+(qsizetype j) const { return const_iterator(i + j); }
        inline const_iterator operator-(qsizetype j) const { return const_iterator(i - j); }
        friend inline const_iterator operator+(qsizetype j, const_iterator k) { return k + j; }
    };
*/

    //using Iterator = std::random_access_iterator<>;
    BackTrace();
    BackTrace(const BackTrace &);
    BackTrace &operator=(const BackTrace &);
    ~BackTrace();

    //const_iterator begin() const;
    //const_iterator end() const;
    QString addrAt(int index) const;
    size_t size() const;

    static BackTrace pick(int offset = 1);
protected:
    static QStringList symbols(void* const* ptr, int size);
    static QString decodeSymbol(const QString& sym);
    static QByteArray cleanupFuncinfo(QByteArray info);
private:
    class Data;
    QExplicitlySharedDataPointer<Data> _d;
};

//static_assert(decltype(BackTrace::begin) == int);

} // namespace system
} // namespace qx

#endif // QX_SYSTEM_BACKTRACE_H
