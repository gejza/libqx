#ifndef QX_VM_JSREF_H
#define QX_VM_JSREF_H

#include "objref.h"

#include <QJSValue>

namespace qx {
namespace vm {

class QJSRef : public AbstractRef
{
public:
	QJSRef() {}
	QJSValue val;
	ObjRef child(const QString &n) const override;
	QStringList ls(const QString& prefix) const override;
	QVariant exec(const QStringList& args) override;
	QString displayName() const override;

	static ObjRef create(const QJSValue &js);
};

} // namespace vm
} // namespace qx

#endif // QX_VM_JSREF_H
