#ifndef QX_DOBJECT_H
#define QX_DOBJECT_H

#include "libqx_global.h"

#include <QSharedDataPointer>
#include <QVariant>
class QVariant;

namespace qx {

class DObjectData;

class LIBQX_EXPORT DObject
{
public:
	DObject();
	DObject(const DObject &);
	DObject &operator=(const DObject &);
	~DObject();

	QMap<int, QVariant> allProps() const;
	QList<int> propIds() const;
	QVariant prop(int pid, const QVariant& def = QVariant()) const;
	QVariant prop(const QString& name, const QVariant& def = QVariant()) const;
	bool hasProp(int pid) const;
	bool removeProp(int pid);

	bool setProperty(int pid, const QVariant& val);
	void setProperty(const QString& name, const QVariant& val);

	QByteArray pack() const;
	void pack(QDataStream &out) const;

	static DObject unpack(const QByteArray& data);
	void unpack(QDataStream& in);

	void dump();
private:
	QSharedDataPointer<DObjectData> m_d;
};

namespace format {

enum {
	WTString = 101,
	WTDateTime,
	WTInt = 120,
	WtIntList = 150,
};

struct DataId
{
	uint16_t type;
	uint16_t pid;
	uint32_t data;
};

static_assert (sizeof(DataId) == 8, "Size is not correct");

/*
class Readed
{
public:
	Readed(const QByteArray& d) : data(d) {}

	class const_iterator : public std::iterator<std::random_access_iterator_tag, const DataId>
	{
		const Readed* _r;
		int _hpos;
	  pointer p;
	public:
	  const_iterator(const Readed* r) : _r(r), _hpos(0) {}
	  const_iterator(const const_iterator& mit) : _r(mit._r), _hpos(mit._hpos) {}
	  const_iterator& operator++() {++_hpos;return *this;}
	  const_iterator operator++(int) {const_iterator tmp(*this); operator++(); return tmp;}
	  bool operator==(const const_iterator& rhs) const {Q_ASSERT(_r == rhs._r); return _hpos==rhs._hpos;}
	  bool operator!=(const const_iterator& rhs) const {Q_ASSERT(_r == rhs._r); return _hpos!=rhs._hpos;}
	  reference operator*() {return *p;}
	};

	const_iterator begin() const {return const_iterator(this);}
	const_iterator end() const;

	uint32_t propId() const {
		return value<DataId>(hpos)->pid & 0xffff;
	}
	uint32_t toInt() const {
		return value<DataId>(hpos)->size;
	}
	QString toString() const;
	QVariant toVariant() const;
	void next() {
		hpos += sizeof(DataId);
	}
	template<typename T>
	const T* value(int pos) const {
		Q_ASSERT(data.size() >= (pos+sizeof(T)));
		return reinterpret_cast<const T*>(data.data() + pos);
	}
private:
	QByteArray data;
};
*/
class LIBQX_EXPORT Readed
{
public:
	Readed(const QByteArray& d) : data(d) {}

	uint32_t propId(int idx) const {
		return dataId(idx)->pid & 0xffff;
	}
	uint32_t toInt(int idx) const {
		return dataId(idx)->data;
	}
	QString toString(int idx) const;
	QVariant toVariant(int idx) const;
protected:
	const DataId* dataId(int idx) const {
		return valueAt<DataId>(idx*sizeof(DataId));
	}
	template<typename T>
	const T* valueAt(int pos) const {
		Q_ASSERT(data.size() >= int(pos+sizeof(T)));
		return reinterpret_cast<const T*>(data.data()+pos);
	}
private:
	QByteArray data;
};

using PropMap = QMap<int, QVariant>;

QByteArray LIBQX_EXPORT pack(const PropMap& m);

/*
class Writed
{
public:
	void insert(uint16_t id, uint32_t num) {
		DataId d{id, sizeof(uint32_t)};
		data.append(reinterpret_cast<const char*>(&d), sizeof(DataId));
		data.append(reinterpret_cast<const char*>(&num), sizeof(num));
	}
	void insert(uint16_t id, const QString& str) {
		DataId d{id, 0};
		d.size = str.length();
		data.append(reinterpret_cast<const char*>(&d), sizeof(DataId));
		data.append(str.toUtf8().data(), d.size);
	}
	QByteArray data;
private:
};
*/

} // namespace format
} // namespace qx

LIBQX_EXPORT QDataStream &operator<<(QDataStream &out, const qx::DObject &o);
LIBQX_EXPORT QDataStream &operator>>(QDataStream &in, qx::DObject &o);

#endif // QX_DOBJECT_H
