#ifndef QX_IO_CONSOLETRAIT_H
#define QX_IO_CONSOLETRAIT_H

#include <QString>

namespace qx {
namespace io {

class ConsoleTrait
{
public:
	ConsoleTrait();
	virtual ~ConsoleTrait() = default;

	virtual QString exec(const QString &) = 0;
	virtual QStringList complete(const QString &, QString& pref) = 0;
};

} // namespace io
} // namespace qx

#endif // QX_IO_CONSOLETRAIT_H
