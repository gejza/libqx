#ifndef QX_DB_DBT_H
#define QX_DB_DBT_H

#include <db.h>
#include <cstring>
#include <QByteArray>

namespace qx {
namespace db {

struct QBT : public DBT
{
	QBT(const QByteArray &key);
};

struct DDBT : public DBT
{
	DDBT() {
		memset(this, 0, sizeof(DBT));
	}
	bool startsWith(const QByteArray &b) const {
		return b.isEmpty() || ((uint)b.size() <= size && std::memcmp(data, b.constData(), b.size()) == 0);
	}
	QByteArray toByteArray() const {
		Q_ASSERT(size <= ulen);
		return QByteArray::fromStdString(std::string(static_cast<const char*>(data), size));
	}
	operator QByteArray() const {
		return toByteArray();
	}
};

template<int SIZE>
struct BBT : public DDBT
{
	BBT() {
		data = buff;
		ulen = sizeof(buff);
		flags = DB_DBT_USERMEM;
	}
	~BBT() {
		if (data != buff && data) {
			std::free(data);
		}
	}
	void append(const QByteArray &b) {
		Q_ASSERT(b.size() <= SIZE);
		memcpy(data, b.constData(), b.size());
		size = b.size();
	}
	void resize(u_int32_t s) {
		if (data == buff) {
			data = nullptr;
		}
		data = std::realloc(data, s);
		ulen = s;
	}
private:
	char buff[SIZE];
};

struct BulkT : public DBT
{
	void init(int count);
	void append(const void* kp, int kl, const void* dp, int dl);
	void append(const QByteArray &k, const QByteArray &d);
private:
	void* _ptr = nullptr;
};

} // namespace db
} // namespace qx

#endif // QX_DB_DBT_H
