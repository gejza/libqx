#ifndef QX_ASSERT_H
#define QX_ASSERT_H

#include "libqx_global.h"
#include "string/format.h"
#include "types.h"
#include <functional>

#include <QLoggingCategory>

QT_FORWARD_DECLARE_CLASS(QString);
QT_FORWARD_DECLARE_CLASS(QMessageLogger);
#include <QList>

namespace qx {

class LIBQX_EXPORT MessageContext {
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

class LIBQX_EXPORT Category {
  Q_DISABLE_COPY(Category)
public:
  // Category() = default;
  // explicit Category(Category&& cat);

  Category(const char *_name, const char *_src) : name(_name), src(_src), _log(name) {}

  const char *categoryName() const { return name; }

  const char *name = nullptr;
  const char *src = nullptr;

  const QLoggingCategory _log;
};

class LIBQX_EXPORT Assert {
public:
  explicit Assert(MessageContext &&ctx) : context(ctx) {}
  const char *cond;
  qx::MessageContext context;
  QStringList msgs;
  bool canContinue = false;

  QString toString(bool full) const;

  void append(int i) { append(QString::number(i)); }

  template <typename T> void append(const T &t) { msgs << t; }
};

using AssertHandler = std::function<void(const Assert &)>;

LIBQX_EXPORT void _assert_v(const Assert &data);
LIBQX_EXPORT AssertHandler setAssertHandler(AssertHandler &&fnc);

template <bool canContinue, typename... Args> inline void _assert(const char *cond, MessageContext &&context, Args &&...args) {
  Assert a(std::move(context));
  a.cond = cond;
  a.canContinue = canContinue;
  (a.append(qx::string::printable(args)), ...);
  _assert_v(a);
}

} // namespace qx

Q_DECLARE_METATYPE(qx::MessageContext)
Q_DECLARE_METATYPE(qx::Category)
Q_DECLARE_METATYPE(qx::Assert)

LIBQX_EXPORT QDebug operator<<(QDebug dbg, const qx::MessageContext &ctx);
LIBQX_EXPORT QDebug operator<<(QDebug dbg, const qx::Assert &a);

// categories
#define QX_MSG_CONTEXT() qx::MessageContext(__FILE__, __LINE__, __PRETTY_FUNCTION__, qx_category().categoryName())
#define QX_MSG_SRCINFO() qx::MessageContext(__FILE__, __LINE__, __PRETTY_FUNCTION__, nullptr)

#define QX_CLASS_CATEGORY                                                                                                                                                                              \
protected:                                                                                                                                                                                             \
  static const qx::Category &qx_category();

#define QX_CLASS_DEFINE_CATEGORY(cls, name)                                                                                                                                                            \
  const qx::Category &cls::qx_category() {                                                                                                                                                             \
	static const qx::Category category(name, #cls);                                                                                                                                                    \
	return category;                                                                                                                                                                                   \
  }

#define QX_DECLARE_CATEGORY() static const qx::Category &qx_category();
#define QX_CATEGORY(name)                                                                                                                                                                              \
  static const qx::Category &qx_category() {                                                                                                                                                           \
	static const qx::Category category(name, __FILE__);                                                                                                                                                \
	return category;                                                                                                                                                                                   \
  }

//static auto qxInfo() {return qCInfo(qx_category()._log); } \
//static auto qxWarning() {return qCWarning(qx_category()._log); } \
 \


#define qxDebug() qCDebug(qx_category()._log)
#define qxInfo() qCInfo(qx_category()._log)
#define qxWarning() qCWarning(qx_category()._log)

// asserts
#define QX_ASSERT(cond, ...) ((cond) ? true : (qx::_assert<true>(#cond, QX_MSG_CONTEXT() __VA_OPT__(, ) __VA_ARGS__), false))
#define QX_ASSERT2(cond, ...) ((cond) ? true : (qx::_assert<true>(#cond, QX_MSG_SRCINFO() __VA_OPT__(, )  __VA_ARGS__), false))
#define QX_ASSERT_C(cond, ...) ((cond) ? static_cast<void>(0) : qx::_assert<false>(#cond, QX_MSG_CONTEXT() __VA_OPT__(, )  __VA_ARGS__))
#define QX_ASSERT2_C(cond, ...) ((cond) ? static_cast<void>(0) : qx::_assert<false>(#cond, QX_MSG_SRCINFO() __VA_OPT__(, )  __VA_ARGS__))
#define QX_ASSERT_R(cond, ret, ...) \
  do { \
      if (!(cond)) { \
          qx::_assert<false>(#cond, QX_MSG_CONTEXT() __VA_OPT__(, ) __VA_ARGS__); \
          ret; \
      } \
  } while (0)
#define QX_WARNING(...) (qx::_assert<true>("warning", QX_MSG_CONTEXT(), __VA_ARGS__))
#define QX_UNREACHABLE() (qx::_assert<false>("unreachable", QX_MSG_SRCINFO()))
#define QX_NOT_IMPLEMENTED(...) \
  (qx::_assert<false>("not implemented", QX_MSG_SRCINFO() __VA_OPT__(, ) __VA_ARGS__))

#define QX_ERROR(...) (qx::_assert<true>("error", QX_MSG_CONTEXT(), __VA_ARGS__))

#endif // QX_ASSERT_H
