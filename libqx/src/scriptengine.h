#ifndef QX_SCRIPTENGINE_H
#define QX_SCRIPTENGINE_H

#include "libqx_global.h"
#include <QObject>
#include <QVariant>
#include "objref.h"

class QJSEngine;
class QJSValue;
class QTextStream;

namespace qx {

class ScriptModule;

//template<typename Ret, typename ...Args>
class Cmd2 : public QDataRef
{
public:
	QStringList ls(const QString&) const override {
		return QStringList();
	}
	QVariant exec(const QStringList& args) override {
		return execfnc(args);
	}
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

class LIBQX_EXPORT ScriptEngine : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit ScriptEngine(QObject *parent = nullptr);
	~ScriptEngine() override;
	static ScriptEngine* instance();

	ScriptModule *module() const {return m_module;}
	QJSEngine *engine() const {return m_engine;}

	QJSValue evaluate(const QString &program, const QString &fileName = QString(), int lineNumber = 1);

	QJSValue evaluateFile(const QString &fileName);

	void addCmd(ObjRef cmd);
	Cmd2 *addCmd(const QString& name, Cmd2::ExecFunc fnc);
	void registerObject(const QString& name, QObject *obj);

	bool checkError(QJSValue value, const QString &program = QString());
	void throwError(const QString &message);

	void registerPlugins();

	void help(QTextStream& out) const;

	void runCmd(const QString& cmd);

	QStringList complete(const QString& cmd, QString& prefix);
protected:
	static ScriptEngine* self;
private:
	QJSEngine* m_engine = nullptr;
	ScriptModule* m_module = nullptr;

	QObjectListRef m_objs;
};

} // namespace qx

#endif // QX_SCRIPTENGINE_H
