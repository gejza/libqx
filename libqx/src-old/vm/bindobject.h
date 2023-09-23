#ifndef QX_VM_BINDOBJECT_H
#define QX_VM_BINDOBJECT_H

#include "objref.h"

#include <QObject>


namespace qx {
namespace vm {

class BindObject : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit BindObject(QObject *parent = nullptr);

	QMetaMethod notifyMethod();
	Q_SIGNAL void updated();

};

/*
class LIBQX_EXPORT BindingRef : public AbstractRef
{
	using Super = AbstractRef;
public:
	BindingRef(AbstractRef* ref);

	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;
	void printdoc(QIODevice* out) const override;

	static ObjRef create(const ObjRef& ref);

	ObjRef _ref;
	BindObject* bo = nullptr;
};
*/

} // namespace vm
} // namespace qx

#endif // QX_VM_BINDOBJECT_H
