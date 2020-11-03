#include "consoletrait.h"

#include <QStringList>

namespace qx {
namespace io {

ConsoleTrait::ConsoleTrait()
{

}

QString ConsoleTraitNull::exec(const QString &)
{
	return QString();
}

QStringList ConsoleTraitNull::complete(const QString &, QString &)
{
	return QStringList();
}

void ConsoleTraitNull::registerObject(const QString &, QObject *)
{

}

} // namespace io
} // namespace qx
