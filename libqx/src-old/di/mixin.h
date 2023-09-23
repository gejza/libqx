#ifndef QX_DI_MIXIN_H
#define QX_DI_MIXIN_H

#include "../libqx_global.h"

#include <QList>

class QVariant;

namespace qx {
namespace di {

class Traits;

class LIBQX_EXPORT Mixin
{
public:
	class Iterator;

	Mixin();
	virtual ~Mixin();

	void addTraits(Traits* t) {m_traits.append(t);}

	template<typename T>
	T* findTraits() {
		for (auto* t:m_traits) {
			auto* ret = dynamic_cast<T*>(t);
			if (ret) {
				return ret;
			}
		}
		return nullptr;
	}
protected:
	QList<Traits*> m_traits;
};

class LIBQX_EXPORT Mixin::Iterator
{
public:
	Iterator(Mixin& m) : m_mixin(m) {}
	bool next();
	QString key() const;
	QVariant value() const;
private:
	Mixin& m_mixin;
	int m_traitIndex = 0;
	int m_propIndex = -1;
};

} // namespace di
} // namespace qx

#endif // QX_DI_MIXIN_H
