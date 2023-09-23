#ifndef QX_ASSERT_H
#define QX_ASSERT_H

#include "libqx_global.h"
#include <functional>

QT_FORWARD_DECLARE_CLASS(QString);
QT_FORWARD_DECLARE_CLASS(QMessageLogger);

namespace qx {

class LIBQX_EXPORT MessageContext
{
public:
    constexpr MessageContext() noexcept = default;
    constexpr MessageContext(const char *fileName, int lineNumber, const char *functionName, const char *categoryName) noexcept
        : line(lineNumber), file(fileName), function(functionName), category(categoryName) {}

    const char *function = nullptr;
    const char *file = nullptr;
    int line = 0;
    const char *category = nullptr;

    QString toString(bool only_src = false) const;

    QMessageLogger logger() const;
};

class Assert
{
public:
    Assert();
};

class LIBQX_EXPORT Category
{
    Q_DISABLE_COPY(Category)
public:
    explicit Category(const char *_category, const char* _src) : name(_category), src(_src) {}

    const char *categoryName() const { return name; }

    const char* name;
    const char* src;
};

} // namespace qx

#define QX_MSG_CONTEXT() qx::MessageContext(__FILE__, __LINE__, __PRETTY_FUNCTION__, qx_category().categoryName())
#define QX_MSG_SRCINFO() qx::MessageContext(__FILE__, __LINE__, __PRETTY_FUNCTION__, nullptr)

#define QX_CLASS_CATEGORY protected: \
    static const qx::Category& qx_category();

#define QX_CLASS_DEFINE_CATEGORY(cls, name) \
const qx::Category& cls::qx_category() \
{ \
        static const qx::Category category(name, #cls); \
        return category; \
}

#define QX_DECLARE_CATEGORY() static const qx::Category& qx_category();
#define QX_CATEGORY(name) \
static const qx::Category& qx_category() \
{ \
        static const qx::Category category(name, __FILE__); \
        return category; \
}


#define QX_UNREACHABLE() qt_assert("unreachable", __FILE__, __LINE__)

#endif // QX_ASSERT_H
