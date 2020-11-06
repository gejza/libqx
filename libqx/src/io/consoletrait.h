#ifndef QX_IO_CONSOLETRAIT_H
#define QX_IO_CONSOLETRAIT_H

#include "../libqx_global.h"
#include <QString>

class QObject;

namespace qx {
namespace io {

class LIBQX_EXPORT ConsoleTrait
{
public:
	ConsoleTrait();
	virtual ~ConsoleTrait() = default;

	virtual QString exec(const QString &) = 0;
	virtual QStringList complete(const QString &, QString& pref) = 0;
};

class LIBQX_EXPORT ConsoleTraitNull : public ConsoleTrait
{
public:
	QString exec(const QString &) Q_DECL_OVERRIDE;
	QStringList complete(const QString &, QString& pref) Q_DECL_OVERRIDE;
	void registerObject(const QString& name, QObject *obj);
};

} // namespace io
} // namespace qx

#endif // QX_IO_CONSOLETRAIT_H
