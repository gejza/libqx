#ifndef QX_IO_CONSOLETRAIT_H
#define QX_IO_CONSOLETRAIT_H

#include "../libqx_global.h"
#include <QHash>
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

class LIBQX_EXPORT ConsoleTraitAliases : public ConsoleTrait
{
public:
	ConsoleTraitAliases(ConsoleTrait* base) : m_base(base) {}
	QString exec(const QString &) Q_DECL_OVERRIDE;
	QStringList complete(const QString &, QString& pref) Q_DECL_OVERRIDE;

	using Cmd = std::function<void(const QStringList&)>;
	void addCmd(const QString& name, Cmd cmd);

	ConsoleTrait* m_base = nullptr;
	QHash<QString,Cmd> m_cmds;
};

class LIBQX_EXPORT ScriptTrait : public ConsoleTrait
{
    using Super = qx::io::ConsoleTrait;
public:
    QString exec(const QString &) override;
    QStringList complete(const QString &, QString &pref) override;
};

} // namespace io
} // namespace qx

#endif // QX_IO_CONSOLETRAIT_H
