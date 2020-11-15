#ifndef QX_EXCEPTION_H
#define QX_EXCEPTION_H

#include "libqx_global.h"
#include <string>

namespace qx {

class LIBQX_EXPORT Exception : public std::exception
{
public:
	Exception(const QString& msg, const char *file, int line, const char *function);

	const char* what() const throw () Q_DECL_OVERRIDE {
		return error_message.c_str();
	}
	std::string error_message;
};

} // namespace qx

#define THROW_ERR(msg) \
	do { \
	throw qx::Exception(msg, QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC); \
	} while (0)

#endif // QX_EXCEPTION_H
