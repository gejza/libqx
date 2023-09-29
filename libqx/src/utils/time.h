#ifndef QX_UTILS_TIME_H
#define QX_UTILS_TIME_H

#include <QElapsedTimer>
#include <chrono>

namespace qx {
namespace utils {

class Time
{
public:
    Time();
};

template<typename TT>
TT fromTimer(QElapsedTimer &t)
{
    if constexpr (std::is_same_v<TT, std::chrono::nanoseconds>) {
        return std::chrono::nanoseconds(t.nsecsElapsed());
    }
    return std::chrono::duration_cast<TT>(std::chrono::milliseconds(t.elapsed()));
}

} // namespace utils
} // namespace qx

#endif // QX_UTILS_TIME_H
