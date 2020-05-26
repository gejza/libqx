#ifndef QX_VM_COMMAND_H
#define QX_VM_COMMAND_H

#include "objref.h"

namespace qx {
namespace vm {

//template<typename Ret, typename ...Args>
class Command : public AbstractRef
{
public:
	QStringList ls(const QString&) const override {
		return QStringList();
	}
	QVariant exec(const QStringList& args) override;
	QString displayName() const override {
		return name;
	}

	//using ExecFunc = std::function<Ret(Args...)>;
	using ExecFunc = std::function<QVariant(const QStringList&)>;

	//using CompleteFunc = std::function<QStringList(const QStringList& prev_args, const QString& arg)>;
	//int exec(const QStringList& args);
	//QStringList completeArg(const QStringList& prev_args, const QString& arg);

	//void setDescription(const QString &description);
	//QString description() const;

	//Flags flags() const;
	//void setFlags(Flags aflags);

	QString name;
	QString description;
	ObjRef::Flags flags;
	ExecFunc execfnc;
	//CompleteFunc complete;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_COMMAND_H
