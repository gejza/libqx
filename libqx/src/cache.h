#ifndef QX_CACHE_H
#define QX_CACHE_H

#include <QHash>

namespace qx {

template <class Key, class T>
class Cache
{
	struct Node {
		inline Node() : keyPtr(0) {}
		inline Node(T *data, int cost)
			: keyPtr(nullptr), t(data), _cost(cost) {}
		const Key *keyPtr;
		T *t;
		int _cost;
		Node *_prev = nullptr;
		Node *_next = nullptr;
	};
	Node *_first = nullptr;
	Node *_last = nullptr;
	QHash<Key, Node> hash;
	int mx;
	int total;

	inline void unlink(Node &n) {
		if (n._prev) n._prev->_next = n._next;
		if (n._next) n._next->_prev = n._prev;
		if (_last == &n) _last = n._prev;
		if (_first == &n) _first = n._next;
		total -= n._cost;
		T *obj = n.t;
		hash.remove(*n.keyPtr);
		erase(obj);
	}
	inline T *relink(const Key &key) {
		typename QHash<Key, Node>::iterator i = hash.find(key);
		if (typename QHash<Key, Node>::const_iterator(i) == hash.constEnd())
			return nullptr;

		Node &n = *i;
		if (_first != &n) {
			if (n._prev) n._prev->_next = n._next;
			if (n._next) n._next->_prev = n._prev;
			if (_last == &n) _last = n._prev;
			n._prev = nullptr;
			n._next = _first;
			_first->_prev = &n;
			_first = &n;
		}
		return n.t;
	}

	Q_DISABLE_COPY(Cache)

public:
	using Fnc = std::function<void(T*)>;

	inline explicit Cache(int maxCost = 100) noexcept;
	inline ~Cache() { clear(); }

	inline int maxCost() const { return mx; }
	void setMaxCost(int m);
	inline int totalCost() const { return total; }

	inline int size() const { return hash.size(); }
	inline int count() const { return hash.size(); }
	inline bool isEmpty() const { return hash.isEmpty(); }
	inline QList<Key> keys() const { return hash.keys(); }

	void clear();
	void forAll(Fnc fnc);

	bool insert(const Key &key, T *object, int cost = 1);
	T *object(const Key &key) const;
	inline bool contains(const Key &key) const { return hash.contains(key); }
	T *operator[](const Key &key) const;

	bool remove(const Key &key);
	T *take(const Key &key);

	Fnc delfnc;
private:
	void trim(int m);
	void erase(T* t);
};

template <class Key, class T>
inline Cache<Key, T>::Cache(int amaxCost) noexcept
	: mx(amaxCost), total(0) {
	delfnc = [](T*t) {delete t;};
}

template <class Key, class T>
inline void Cache<Key,T>::clear()
{ while (_first) { erase(_first->t); _first = _first->_next; }
	hash.clear(); _last = nullptr; total = 0; }

template<class Key, class T>
inline void Cache<Key,T>::forAll(Cache::Fnc fnc)
{
	Node* n = _last;
	while (n) {
		fnc(n->t);
		n = n->_prev;
	}
}

template <class Key, class T>
inline void Cache<Key,T>::setMaxCost(int m)
{ mx = m; trim(mx); }

template <class Key, class T>
inline T *Cache<Key,T>::object(const Key &key) const
{ return const_cast<Cache<Key,T>*>(this)->relink(key); }

template <class Key, class T>
inline T *Cache<Key,T>::operator[](const Key &key) const
{ return object(key); }

template <class Key, class T>
inline bool Cache<Key,T>::remove(const Key &key)
{
	typename QHash<Key, Node>::iterator i = hash.find(key);
	if (typename QHash<Key, Node>::const_iterator(i) == hash.constEnd()) {
		return false;
	} else {
		unlink(*i);
		return true;
	}
}

template <class Key, class T>
inline T *Cache<Key,T>::take(const Key &key)
{
	typename QHash<Key, Node>::iterator i = hash.find(key);
	if (i == hash.end())
		return nullptr;

	Node &n = *i;
	T *t = n.t;
	n.t = nullptr;
	unlink(n);
	return t;
}

template <class Key, class T>
bool Cache<Key,T>::insert(const Key &akey, T *aobject, int acost)
{
	remove(akey);
	if (acost > mx) {
		erase(aobject);
		return false;
	}
	trim(mx - acost);
	Node sn(aobject, acost);
	typename QHash<Key, Node>::iterator i = hash.insert(akey, sn);
	total += acost;
	Node *n = &i.value();
	n->keyPtr = &i.key();
	if (_first) _first->_prev = n;
	n->_next = _first;
	_first = n;
	if (!_last) _last = _first;
	return true;
}

template <class Key, class T>
void Cache<Key,T>::trim(int m)
{
	Node *n = _last;
	while (n && total > m) {
		Node *u = n;
		n = n->_prev;
		unlink(*u);
	}
}

template <class Key, class T>
void Cache<Key,T>::erase(T* t) {
	Q_ASSERT(delfnc);
	delfnc(t);
}

} // namespace qx

#endif // QX_CACHE_H
