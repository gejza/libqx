#ifndef QX_VM_JSREF_H
#define QX_VM_JSREF_H

#include "objref.h"

#include <QJSValue>

namespace qx {
class ScriptEngine;
namespace vm {

class QJSRef : public AbstractRef
{
public:
	QJSRef() {}
	//TODO: dodelat
	Flags flags() const override {return Flags();}
	QVariant eval(Context *ctx) override;

	QJSValue val;
	ObjRef member(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QString displayName() const override;

	static ObjRef create(const QJSValue &js);
};

class ScriptRef : public CallRef
{
	using Super = CallRef;
public:
	ScriptRef(ScriptEngine* eng);
	QVariant eval(Context *ctx) override;

//	QJSValue val;
//	ObjRef member(const QString &n) const override;
//	QStringList ls(const QString& prefix) const override;
	//QVariant exec(const QStringList& args) override;
	QString displayName() const override;


//	static ObjRef create(const QJSValue &js);
private:
	QPointer<ScriptEngine> m_eng;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_JSREF_H
