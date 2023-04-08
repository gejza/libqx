#ifndef QX_CL_ARGUMENT_H
#define QX_CL_ARGUMENT_H

#include "../libqx_global.h"

#include <QString>
#include <QStringList>

namespace qx {
namespace cl {

class LIBQX_EXPORT Argument
{
public:
	enum Flag {
		HiddenFromHelp = 1 << 0,
		Required = 1 << 1,
		Multiply = 1 << 2,
	};
	Q_DECLARE_FLAGS(Flags, Flag)

	Q_DISABLE_COPY(Argument)
	Argument() = default;
	virtual ~Argument() = default;

	virtual void setValue(const QString& arg) = 0;

	QString description() const {return m_description;}
	Argument& setDescription(const QString &description) {m_description=description;return *this;}

	bool isReqValue() const {return m_flags & Required;}
	bool isOptional() const {return !isReqValue();}
    void setRequired(bool req) { if (req) m_flags |= Required; else m_flags &= ~Required; }

	bool isMultiply() const {return m_flags & Multiply;}

	QString syntax() const;

	QString name;
protected:
	QString m_description;
	Flags m_flags;
};

class LIBQX_EXPORT ArgumentValue : public Argument
{
public:
	ArgumentValue(QString* ref) : m_ref(ref) {}
	void setValue(const QString& value) Q_DECL_OVERRIDE;
private:
	QString* m_ref = nullptr;
};

class LIBQX_EXPORT ArgumentValueList : public Argument
{
public:
	ArgumentValueList(QStringList* ref);
	void setValue(const QString& value) Q_DECL_OVERRIDE;
private:
	QStringList* m_ref = nullptr;
};

} // namespace cl
} // namespace qx

#endif // QX_CL_ARGUMENT_H
