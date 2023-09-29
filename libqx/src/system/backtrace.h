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
    class Symbol
    {
    public:
        QString module;
        QString function;
    };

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

    static Symbol decodeSymbol(const QString &sym);

protected:
    static QStringList symbols(void* const* ptr, int size);
    static QByteArray cleanupFuncinfo(QByteArray info);
private:
    class Data;
    QExplicitlySharedDataPointer<Data> _d;
};

//static_assert(decltype(BackTrace::begin) == int);

} // namespace system
} // namespace qx

#endif // QX_SYSTEM_BACKTRACE_H
