#ifndef QX_EXCEPTION_H
#define QX_EXCEPTION_H

#include "libqx_global.h"
#include <string>

namespace qx {

struct SourceInfo
{
	SourceInfo() = default;
	SourceInfo(const char *_file, int _line, const char *_function) : file(_file), line(_line), function(_function) {}
	const char *file = nullptr;
	int line = 0;
	const char *function = nullptr;
};

class LIBQX_EXPORT Exception : public std::exception
{
public:
	Exception(const QString& msg, const char *_file, int _line, const char *_function);

	const char* what() const throw () Q_DECL_OVERRIDE {
		return error_message.c_str();
	}
	std::string error_message;
	SourceInfo src;
};

} // namespace qx

QDebug LIBQX_EXPORT operator<<(QDebug debug, const qx::SourceInfo &src);

#define THROW_ERR(msg) \
	do { \
	qCritical() << "Exception: " << msg; \
	throw qx::Exception(msg, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC); \
	} while (0)

#endif // QX_EXCEPTION_H
