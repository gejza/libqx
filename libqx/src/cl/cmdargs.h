#ifndef QX_CL_CMDARGS_H
#define QX_CL_CMDARGS_H

#include "optionsdescription.h"

namespace qx {
namespace cl {

class LIBQX_EXPORT Argument
{
public:
	Q_DISABLE_COPY(Argument)
	Argument() = default;
	virtual ~Argument() = default;

	virtual void setValue(const QString& arg) = 0;

	QString name;
	QString description;
	QString syntax;
};

class ArgumentValue : public Argument
{
public:
	ArgumentValue(QString* ref) : m_ref(ref) {}
	void setValue(const QString& value) Q_DECL_OVERRIDE;
private:
	QString* m_ref = nullptr;
};

class LIBQX_EXPORT CmdArgs : public OptionsDescription
{
public:
	CmdArgs();

	void addArgument(Argument* arg) {m_args << arg;}
	ArgumentValue& addArgument(const QString& name, QString* str);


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
