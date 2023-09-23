#ifndef QX_SCRIPTENGINE_H
#define QX_SCRIPTENGINE_H

#include "libqx_global.h"
#include "vm/context.h"
#include <QObject>
#include <QVariant>

class QJSEngine;
class QJSValue;
class QTextStream;

namespace qx {

class ScriptModule;

class LIBQX_EXPORT JSContext : public vm::CallContext
{
	using Super = vm::CallContext;
public:
	explicit JSContext(QJSEngine* eng, Context* parent);
	bool parse(const QString& cmd);
	QStringList complete(const QString &prefix);
	//QString prefix;
	void run();
public:
	QJSEngine* _eng = nullptr;
	QString _cmd;
};

class LIBQX_EXPORT ScriptEngine : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
    explicit ScriptEngine(QJSEngine* engine, QObject *parent = nullptr);
	~ScriptEngine() override;

	ScriptModule *module() const {return m_module;}
	QJSEngine *engine() const {return m_engine;}

	QJSValue evaluate(const QString &program, const QString &fileName = QString(), int lineNumber = 1);

	QJSValue evaluateFile(const QString &fileName);

	void registerObject(const QString& name, QObject *obj);

	bool checkError(QJSValue value, const QString &program = QString());
	void throwError(const QString &message);

	void registerPlugins();

	void help(QTextStream& out) const;

    QString runCmd(const QString& cmd);

    QStringList complete(const QString& cmd, QString& prefix);

    static ScriptEngine* instance();
    static void initEngine(QJSEngine* engine, QObject *parent = nullptr);
protected:
	static ScriptEngine* self;
private:
	QJSEngine* m_engine = nullptr;
	ScriptModule* m_module = nullptr;
};

} // namespace qx

#endif // QX_SCRIPTENGINE_H
