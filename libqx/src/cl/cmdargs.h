#ifndef QX_CL_CMDARGS_H
#define QX_CL_CMDARGS_H

#include "optionsdescription.h"
#include "option.h"

namespace qx {
namespace cl {

class Argument;
class ArgumentValue;
class ArgumentValueList;

class LIBQX_EXPORT CmdArgs : public OptionsDescription
{
public:
	CmdArgs();

	void addArgument(Argument* arg) {m_args << arg;}

	ArgumentValue& addArgument(const QString& name, QString* str, bool req = false);
	ArgumentValueList& addArgument(const QString& name, QStringList* str, const QString& desc = QString());

	int parse(const QStringList& args);

	int process(const QStringList& args);

	int process();

	//! Arguments which did not belong to any option.
	QStringList positionalArgumentList;

	void showVersion();
	void showHelp();
	QString helpText() const;
private:
	QList<Argument*> m_args;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_CMDARGS_H
