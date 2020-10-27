#ifndef QX_CONSOLETRAIT_H
#define QX_CONSOLETRAIT_H

#include <QString>

namespace qx {

class ConsoleTrait
{
public:
	ConsoleTrait();
	virtual ~ConsoleTrait() = default;

	virtual QString exec(const QString &) = 0;
	virtual QStringList complete(const QString &, QString& pref) = 0;
};

} // namespace qx

#endif // QX_CONSOLETRAIT_H
