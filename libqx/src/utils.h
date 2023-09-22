#ifndef QX_UTILS_H
#define QX_UTILS_H

#include "libqx_global.h"

#include <QCoreApplication>
#include <QDeadlineTimer>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QQueue>
#include <QtGlobal>
#include <QtEndian>
#include <functional>

struct QMetaObject;
class QObject;
class QJsonObject;
class QCborStreamWriter;

namespace qx {

class AtScopeExit
{
public:
	using Fnc = std::function<void()>;
	AtScopeExit(Fnc fnc) : _fnc(fnc) {}
	~AtScopeExit() {
		if (_fnc) {
			_fnc();
		}
	}
	void cancel() {
		_fnc = nullptr;
	}
private:
	Fnc _fnc;
};

class LIBQX_EXPORT Utils
{
	Q_DECLARE_TR_FUNCTIONS(Utils)
public:
	enum class TimeUnit {
		Seconds,
		MiliSeconds,
		NanoSeconds,
	};
    static QString objectName(const QObject* obj);

	static QString classNameString(const char* clsname);
	static QString classNameString(const QMetaObject* mo);

	static QString pathAbsolute(const QString &fp);
	static QString pathParent(const QString& p);
	static QString pathFileName(const QString& p);

	static QString fileSizeToString(qint64 size);
	static QString nsecsToString(qint64 t);
	static QString msecsToString(qint64 t);
	static QString secsToString(qint64 t);
	static QString timeToString(qint64 t, TimeUnit unit);
	static QString avgToString(int n, qint64 t, TimeUnit tu);
	static QString percentToString(qint64 v, qint64 tot);

	static QString printable(const QByteArray& data);

    static QByteArray fileContent(const QString& fn);
    static bool fileWriteContent(const QString& fn, const QByteArray& data);

	static QStringList parseCsvLine(const QString& line, int lineno);

    static QByteArray jsonToByteArray(const QJsonObject& json);
    static QByteArray jsonToByteArray(const QJsonArray& json);

	static void loadJsonToObject(QObject* o, const QJsonObject& json);
	static void saveJsonFromObject(QJsonObject& json, const QObject* o);
	static QJsonObject saveJsonFromObject(const QObject* o);

	template<typename T>
	static QJsonArray saveJsonFromObjects(const QList<T*>& ol) {
		QJsonArray arr;
		for (auto* o : ol) {
			arr.append(saveJsonFromObject(o));
		}
		return arr;
	}

    static QJsonObject rectToJson(const QRect& rect);
    static QRect rectFromJson(const QJsonObject& json);

    Q_DECL_DEPRECATED static void writeCbor(QCborStreamWriter& writer, const QVariant& value);
};

template<typename T>
inline QByteArray pack(const T& v) {
	return QByteArray::fromRawData((const char*)&v, sizeof(T));
}

template<typename T>
inline QByteArray pack_be(const T& v) {
	QByteArray ret;
	ret.resize(sizeof(T));
	qToBigEndian(v, ret.data());
	return ret;
}

template<typename T>
inline T unpack(const QByteArray& v) {
	Q_ASSERT(v.size() == sizeof(T));
	return *reinterpret_cast<const T*>(v.constData());
}

template<typename T>
inline T unpack_be(const QByteArray& v) {
	Q_ASSERT(v.size() == sizeof(T));
	return qFromBigEndian(*reinterpret_cast<const T*>(v.constData()));
}

class LIBQX_EXPORT AvgCounter
{
public:
	void add(qint64 n) {
		_cnt++;
		_tot += n;
	}
	qint64 count() const {return _cnt;}
	qint64 avg() const {return _cnt ? (_tot/_cnt):0;}
protected:
	qint64 _cnt = 0;
	qint64 _tot = 0;
};

/**
 * @brief The TimerWatch class
 *
 * Util for measure time intrvals
 */
class LIBQX_EXPORT TimerWatch : public QElapsedTimer
{
public:
	qint64 makeStep() {
		qint64 t = elapsed();
		qint64 r = t - _laststep;
		_laststep = t;
		return r;
	}
	void stop() {
		if (isValid()) {
			_total = elapsed();
			invalidate();
		}
	}
	qint64 total() const {
		return isValid() ? (_total+elapsed()) : _total;
	}
protected:
	qint64 _laststep = 0;
	qint64 _total = 0;
};

class LIBQX_EXPORT RateCalc
{
public:
	using time  = int64_t;
	using num = int64_t;
	struct Rate
	{
		time t = 0;
		num n = 0;

		Rate& operator+=(const Rate& r) {
			t += r.t;
			n += r.n;
			return *this;
		}
		Rate& operator-=(const Rate& r) {
			t -= r.t;
			n -= r.n;
			return *this;
		}

		qreal numPerTime(time d = 1) const {
			if (t) {
				return qreal(n * d) / t;
			}
			return 0;
		}
		qreal timePerNum(num d = 1) const {
			if (n) {
				return qreal(t * d) / n;
			}
			return 0;
		}
	};

	const Rate& addDiff(time t, num n = 1);
	const Rate& rate() const {return _sum;}
	void setMaxTime(time mt) {_max_time = mt;}
private:
	//num _max_num = -1;
	time _max_time = -1;
	Rate _curr;
	Rate _sum;
	QQueue<Rate> _q;
};

class LIBQX_EXPORT RateTimer
{
public:
	RateTimer(RateCalc::time max = 1000) {
		_rate.setMaxTime(max);
	}
	void start() {_timer.start();}
	void stop() {_timer.stop();}
	void addNumbers(RateCalc::num n);
	qint64 msecTotal() const {return _timer.total();}
	qreal ratio() const {return _rate.rate().numPerTime(1000); }
	qint64 estimate(qint64 tot) const {return _rate.rate().timePerNum(tot);}
private:
	TimerWatch _timer;
	RateCalc _rate;
};

/**
 * @brief The DelayTimer class is for delayed actions
 */
class LIBQX_EXPORT DelayTimer : public QObject
{
	Q_OBJECT
public:
	void activate(int msecs);
	Q_SIGNAL void activated();
protected:
	void onTimeout();
private:
	bool _planned = false;
	QDeadlineTimer _timer;
};

//TODO
/*class LIBQX_EXPORT CheckTimer
{
public:
	CheckTimer(int nsec);
	~CheckTimer();
private:
	int _nsec;
	QElapsedTimer _timer;
};*/

class RefCount
{
public:
	inline bool ref() noexcept {
		int count = atomic.loadAcquire();
#if !defined(QT_NO_UNSHARABLE_CONTAINERS)
		if (count == 0) // !isSharable
			return false;
#endif
		if (count != -1) // !isStatic
			atomic.ref();
		return true;
	}
	inline bool deref() noexcept {
		int count = atomic.loadAcquire();
#if !defined(QT_NO_UNSHARABLE_CONTAINERS)
		if (count == 0) // !isSharable
			return false;
#endif
		if (count == -1) // isStatic
			return true;
		return atomic.deref();
	}
#if !defined(QT_NO_UNSHARABLE_CONTAINERS)
	bool setSharable(bool sharable) noexcept
	{
		Q_ASSERT(!isShared());
		if (sharable)
			return atomic.testAndSetRelaxed(0, 1);
		else
			return atomic.testAndSetRelaxed(1, 0);
	}
	bool isSharable() const noexcept
	{
		// Sharable === Shared ownership.
		return atomic.loadAcquire() != 0;
	}
#endif
	bool isStatic() const noexcept
	{
		// Persistent object, never deleted
		return atomic.loadAcquire() == -1;
	}
	bool isShared() const noexcept
	{
		int count = atomic.loadAcquire();
		return (count != 1) && (count != 0);
	}
	void initializeOwned() noexcept { atomic.storeRelease(1); }
	void initializeUnsharable() noexcept { atomic.storeRelease(0); }
	QAtomicInt atomic;
};

template<class CharT>
constexpr uint32_t Hash32_CT( const CharT * str, size_t n, uint32_t basis = UINT32_C( 2166136261 ) ) {
    return n == 0 ? basis : Hash32_CT<CharT>( str + 1, n - 1, ( basis ^ str[ 0 ] ) * UINT32_C( 16777619 ) );
}

template<class CharT>
constexpr uint64_t Hash64_CT( const CharT * str, size_t n, uint64_t basis = UINT64_C( 14695981039346656037 ) ) {
    return n == 0 ? basis : Hash64_CT<CharT>( str + 1, n - 1, ( basis ^ str[ 0 ] ) * UINT64_C( 1099511628211 ) );
}

template<class CharT, size_t N>
constexpr uint32_t Hash32_CT( const CharT ( &s )[ N ] ) {
    return Hash32_CT( s, N - 1 );
}

template<class CharT, size_t N>
constexpr uint64_t Hash64_CT( const CharT ( &s )[ N ] ) {
    return Hash64_CT( s, N - 1 );
}

} // namespace qx

#define QX_UNREACHABLE() qt_assert("unreachable", __FILE__, __LINE__)

#endif // QX_UTILS_H
