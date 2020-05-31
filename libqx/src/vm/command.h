#ifndef QX_VM_COMMAND_H
#define QX_VM_COMMAND_H

#include "objref.h"

namespace qx {
namespace vm {

class AbstractCommand : public AbstractRef
{
public:
	AbstractCommand(const QString& name) : m_name(name) {}
	Flags flags() const override {return Flag::Callable;}
	QStringList ls(const QString&) const override {
		return QStringList();
	}
	QString displayName() const override {
		return m_name;
	}
	AbstractCommand& setDescription(const QString &description) {m_description=description;return *this;}
	QString description() const;

	//Flags flags() const;
	//void setFlags(Flags aflags);

private:
	QString m_name;
	ObjRef::Flags m_flags;
	QString m_description;
};

class Command : public AbstractCommand
{
	using Super = AbstractCommand;
public:
	explicit Command(const QString& name) : Super(name) {}
	QVariant eval(Context *ctx) override;

	//using ExecFunc = std::function<Ret(Args...)>;
	using ExecFunc = std::function<QVariant(Context *ctx)>;

	//using CompleteFunc = std::function<QStringList(const QStringList& prev_args, const QString& arg)>;
	//int exec(const QStringList& args);
	//QStringList completeArg(const QStringList& prev_args, const QString& arg);

	ExecFunc execfnc;
	//CompleteFunc complete;
private:
};

template<typename T>
T convarg(const QString& str);

template<typename Ret, typename... Args>
class CommandV : public AbstractCommand
{
	using Super = AbstractCommand;
public:
	explicit CommandV(const QString& name) : Super(name) {}
	QVariant eval(Context *ctx) override;
//	{
//		if (std::is_void<Ret>::value) {
//			exec(convarg<Args...>(args));
//			return QVariant();
//		}
//		else {
//			Ret ret = exec(convarg<Args...>(args));
//			return QVariant::fromValue(ret);
//		}

//	}

	using ExecFunc = std::function<Ret(Args...)>;

	//using CompleteFunc = std::function<QStringList(const QStringList& prev_args, const QString& arg)>;
	//int exec(const QStringList& args);
	//QStringList completeArg(const QStringList& prev_args, const QString& arg);

	ExecFunc execfnc;
	//CompleteFunc complete;
};

template<>
inline QVariant CommandV<void>::eval(Context* ctx) {
	Q_UNUSED(ctx);
	execfnc();
	return QVariant();
}

template<>
inline QVariant CommandV<void, QString>::eval(Context* ctx) {
	Q_UNUSED(ctx);
	//execfnc(args.value(0));
	return QVariant();
}

} // namespace vm
} // namespace qx

#endif // QX_VM_COMMAND_H
