#ifndef QX_IO_LINEBLOCK_H
#define QX_IO_LINEBLOCK_H

#include "../libqx_global.h"
#include "../utils.h"
#include <QList>

namespace qx {
namespace io {



class LIBQX_EXPORT LineBlockData
{
public:
	virtual ~LineBlockData() = default;
	Q_DISABLE_COPY(LineBlockData);
	RefCount ref;
};

class LIBQX_EXPORT LineBlock
{
public:
	enum class RenderFormat {
		Plain = 0,
		AnsiEscape,
		//Html,
	};
	enum RenderOption {
		 NoOptions = 0x0,
		 ShowTabs = 0x1,
		 ShowAll = 0x2,
		 SqueezeBlank = 0x4
	 };
	 Q_DECLARE_FLAGS(RenderOptions, RenderOption)

	enum StyleOption {
		 FS_Normal = 0x0,
		 FS_Bold = 0x1,
		 FS_Underline = 0x2,
		 FS_Reversed = 0x4,
	 };
	 Q_DECLARE_FLAGS(StyleOptions, StyleOption)

	LineBlock() = default;
	virtual ~LineBlock() = default;

	virtual int minimumSize() const = 0;
	virtual int sizeFix(int s) const = 0;

	QString toString(RenderFormat fmt, int max_width, RenderOptions ro) const;

	LineBlock& setForegroundColor(Qt::GlobalColor c) {
		_fg_color = c;
		return *this;
	}
	LineBlock& setBackgroundColor(Qt::GlobalColor c) {
		_bg_color = c;
		return *this;
	}

	Qt::GlobalColor _fg_color = Qt::transparent;
	Qt::GlobalColor _bg_color = Qt::transparent;
	int _margin = 0; // minimum
	int _priority = 0;
	StyleOptions _style;

	Q_DISABLE_COPY(LineBlock);
protected:
	virtual QString render(RenderFormat fmt, int max_width, RenderOptions ro) const = 0;
	QString renderAttr(const QString& str) const;
};

class LIBQX_EXPORT LineBlockSpace : public LineBlock
{
public:
	int min = 1;
};

class LIBQX_EXPORT LineBlockString : public LineBlock
{
public:
	LineBlockString(const QString& s = "") : str(s) {}
	QString render(RenderFormat fmt, int max_width, RenderOptions ro) const Q_DECL_OVERRIDE;
	int minimumSize() const  Q_DECL_OVERRIDE {return str.size();}
	int sizeFix(int) const Q_DECL_OVERRIDE {return str.size();}

	QString str;

//	LineBlockString& operator << (Qt::GlobalColor)
//	{
//		return *this;
//	}

	template<typename T>
	LineBlockString& operator << (const T& t) {
		str.append(t);
		return *this;
	}
};

class LIBQX_EXPORT LineBlockProgress : public LineBlock
{
public:
	LineBlockProgress(qint64 val, qint64 max, qint64 alred) : _val(val), _max(max), _alred(alred) {}
	QString render(RenderFormat fmt, int max_width, RenderOptions ro) const Q_DECL_OVERRIDE;
	int minimumSize() const  Q_DECL_OVERRIDE {return 6;}
	int sizeFix(int s) const Q_DECL_OVERRIDE {return s;}

	qint64 _val = 0;
	qint64 _min = 0;
	qint64 _max = 100;
	qint64 _alred = 0;

	enum Option {
		 NoOptions = 0x0,
		 ShowTabs = 0x1,
		 ShowAll = 0x2,
		 SqueezeBlank = 0x4
	 };
	 Q_DECLARE_FLAGS(Options, Option)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(LineBlockProgress::Options)

template<typename T>
class LineBlockManipulator
{
public:
	LineBlockManipulator(T* lb) : _lb(lb) {}
	T* operator->() {return _lb;}
	T* _lb;

	template<typename V>
	T& operator << (const V& v) {
		*_lb << v;
		return *_lb;
	}
};

class LIBQX_EXPORT LineBlockList : public LineBlock
{
public:
	LineBlockList() = default;
	int minimumSize() const  Q_DECL_OVERRIDE;
	int sizeFix(int s) const Q_DECL_OVERRIDE {return s;}

	template<typename T, class ...Args>
	LineBlockManipulator<T> addBlock(Args... args) {
		auto* ret = new T(std::forward<Args>(args)...);
		childs.append(ret);
		return ret;
	}
	QList<LineBlock*> childs;

	LineBlockManipulator<LineBlockList> addList();
	LineBlockManipulator<LineBlockString> addString(const QString& str);
	LineBlockManipulator<LineBlockString> addString(Qt::GlobalColor d);
	LineBlockManipulator<LineBlockString> addString(Qt::GlobalColor d, const QString& str);
	LineBlockManipulator<LineBlockProgress> addProgress(qint64 value, qint64 max, qint64 alred);
protected:
	QString render(RenderFormat fmt, int max_width, RenderOptions ro) const Q_DECL_OVERRIDE;
};


template<typename T>
class LIBQX_EXPORT LineBlockPtr
{
public:
	T* _d = nullptr;
	inline LineBlockPtr<T> & operator=(const LineBlockPtr<T> &o) {
		if (o._d != _d) {
			if (o._d)
				o._d->ref.ref();
			T *old = _d;
			_d = o._d;
			if (old && !old->ref.deref())
				delete old;
		}
		return *this;
	}
	inline LineBlockPtr &operator=(T *o) {
		if (o != _d) {
			if (o)
				o->ref.ref();
			T *old = _d;
			_d = o;
			if (old && !old->ref.deref())
				delete old;
		}
		return *this;
	}
};


//inline LineBlockString& operator<<(LineBlockList& b, Qt::GlobalColor c)
//{
//	// write obj to stream
//	auto ret = b.addBlock<LineBlockString>();
//	ret.color = c;
//	return ret;
//}

} // namespace io
} // namespace qx

#endif // QX_IO_LINEBLOCK_H
