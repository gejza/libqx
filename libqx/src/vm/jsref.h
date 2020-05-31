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

class ScriptRef : public AbstractRef
{
public:
	ScriptRef(ScriptEngine* eng);
	Flags flags() const override {return Flags(Flag::Callable);}
	int childCount() const override {return _src.size();}
	ObjRef child(int index) const override {return _src.at(index);}
	QVariant eval(Context *ctx) override;

//	QJSValue val;
//	ObjRef member(const QString &n) const override;
//	QStringList ls(const QString& prefix) const override;
	//QVariant exec(const QStringList& args) override;
	QString displayName() const override;

	void add(const ObjRef& ref);

//	static ObjRef create(const QJSValue &js);
private:
	QPointer<ScriptEngine> m_eng;
	QVector<ObjRef> _src;
};

} // namespace vm
} // namespace qx

#endif // QX_VM_JSREF_H
