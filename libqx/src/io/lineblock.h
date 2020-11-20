#ifndef QX_IO_LINEBLOCK_H
#define QX_IO_LINEBLOCK_H

#include "../libqx_global.h"
#include "../utils.h"
#include <QList>

namespace qx {
namespace io {

class LineBlockData;
class LineBlockRenderer;

template<typename T>
class LineBlockPtr
{
public:
	T* _d = nullptr;
	T* data() {return _d;}
	const T* data() const {return _d;}
	T* operator->() {return _d;}
	const T* operator->() const {return _d;}
	inline LineBlockPtr<T> & operator=(const LineBlockPtr<T> &o) {
		if (o._d != _d) {
			if (o._d)
				o._d->ref();
			T *old = _d;
			_d = o._d;
			if (old)
				old->deref();
		}
		return *this;
	}
	inline LineBlockPtr &operator=(T *o) {
		if (o != _d) {
			if (o)
				o->ref();
			T *old = _d;
			_d = o;
			if (old)
				old->deref();
		}
		return *this;
	}
};

#define LB_DECLARE_DATA(Class) \
	public: \
	using Data = LineBlock##Class##Data; \
	protected: \
	inline LineBlock##Class##Data* d_ptr() \
	{ return dynamic_cast<LineBlock##Class##Data*>(_d.data());} \
	const LineBlock##Class##Data* d_ptr() const \
	{ return dynamic_cast<const LineBlock##Class##Data*>(_d.data());} \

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
	LineBlock(LineBlockData* d);
	//virtual ~LineBlock() = default;
	LineBlockData* operator->() {return d_ptr();}
	const LineBlockData* operator->() const {return d_ptr();}
	//virtual int minimumSize() const = 0;
	//virtual int sizeFix(int s) const = 0;

	QString toString(RenderFormat fmt, int max_width, RenderOptions ro) const;

	LineBlock& setForegroundColor(Qt::GlobalColor c);
	LineBlock& setBackgroundColor(Qt::GlobalColor c);
	void setMargin(int m);
protected:
	//virtual QString render(RenderFormat fmt, int max_width, RenderOptions ro) const = 0;
	//QString renderAttr(const QString& str) const;
protected:
	inline LineBlockData* d_ptr() {return _d.data();}
	inline const LineBlockData* d_ptr() const { return _d.data();}
	LineBlockPtr<LineBlockData> _d;
};

class LIBQX_EXPORT LineBlockData
{
public:
	LineBlockData() = default;
	virtual ~LineBlockData() = default;
	Q_DISABLE_COPY(LineBlockData);
	void ref() {_ref.ref();}
	void deref() {if (!_ref.deref()) delete this;}

	Qt::GlobalColor _fg_color = Qt::transparent;
	Qt::GlobalColor _bg_color = Qt::transparent;
	LineBlock::StyleOptions _style;
	int _margin = 0; // minimum
	int _priority = 0;

	virtual void render(LineBlockRenderer& rn) const;
protected:
	virtual void renderInt(LineBlockRenderer& rn) const = 0;
	RefCount _ref;
};

inline LineBlock &LineBlock::setForegroundColor(Qt::GlobalColor c) {
	_d->_fg_color = c;
	return *this;
}

inline LineBlock &LineBlock::setBackgroundColor(Qt::GlobalColor c) {
	_d->_bg_color = c;
	return *this;
}

inline void LineBlock::setMargin(int m)
{
	_d->_margin = m;
}

class LIBQX_EXPORT LineBlockStringData : public LineBlockData
{
public:
	LineBlockStringData(const QString& s = "") : str(s) {}
	//int minimumSize() const  Q_DECL_OVERRIDE {return d_ptr()->str.size();}
	//int sizeFix(int) const Q_DECL_OVERRIDE {return d_ptr()->str.size();}
	void renderInt(LineBlockRenderer& rn) const Q_DECL_OVERRIDE;

	friend class LineBlockString;
protected:
	QString str;
};

class LIBQX_EXPORT LineBlockString : public LineBlock
{
	using Super = LineBlock;
public:
	LineBlockString(const QString& s = "") : Super(new LineBlockStringData(s)) {}
	//QString render(RenderFormat fmt, int max_width, RenderOptions ro) const Q_DECL_OVERRIDE;


	template<typename T>
	void append(const T& t) {
		d_ptr()->str.append(t);
	}

	LineBlockStringData* operator->() {return d_ptr();}
//	LineBlockString& operator << (Qt::GlobalColor)
//	{
//		return *this;
//	}

	template<typename T>
	LineBlockString& operator << (const T& t) {
		append(t);
		return *this;
	}
private:
	LB_DECLARE_DATA(String);
};

class LIBQX_EXPORT LineBlockProgressData : public LineBlockData
{
public:
	LineBlockProgressData(qint64 val, qint64 max, qint64 alred) : _val(val), _max(max), _alred(alred) {}
	//int minimumSize() const  Q_DECL_OVERRIDE {return d_ptr()->str.size();}
	//int sizeFix(int) const Q_DECL_OVERRIDE {return d_ptr()->str.size();}
	void renderInt(LineBlockRenderer& rn) const Q_DECL_OVERRIDE;

	friend class LineBlockProgress;
protected:
	qint64 _val = 0;
	qint64 _min = 0;
	qint64 _max = 100;
	qint64 _alred = 0;
};

class LIBQX_EXPORT LineBlockProgress : public LineBlock
{
	using Super = LineBlock;
public:
	LineBlockProgress(qint64 val, qint64 max, qint64 alred)
		: Super(new LineBlockProgressData(val, max, alred)) {}
	//QString render(RenderFormat fmt, int max_width, RenderOptions ro) const Q_DECL_OVERRIDE;



	enum Option {
		 NoOptions = 0x0,
		 ShowTabs = 0x1,
		 ShowAll = 0x2,
		 SqueezeBlank = 0x4
	 };
	 Q_DECLARE_FLAGS(Options, Option)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(LineBlockProgress::Options)

class LIBQX_EXPORT LineBlockListData : public LineBlockData
{
public:
	LineBlockListData() = default;
	QList<LineBlock> childs;
protected:
	void renderInt(LineBlockRenderer& rn) const Q_DECL_OVERRIDE;
};

class LIBQX_EXPORT LineBlockList : public LineBlock
{
	using Super = LineBlock;
public:
	LineBlockList() : Super(new LineBlockListData()) {}
	//int minimumSize() const  Q_DECL_OVERRIDE;
	//int sizeFix(int s) const Q_DECL_OVERRIDE {return s;}

	template<typename T, class ...Args>
	T addBlock(Args... args) {
		T b(std::forward<Args>(args)...);
		//auto* ret = new T::Data(std::forward<Args>(args)...);
		d_ptr()->childs.append(b);
		return b;
	}

	LineBlockList addList();
	LineBlockString addString(const QString& str);
	LineBlockString addString(Qt::GlobalColor d);
	LineBlockString addString(Qt::GlobalColor d, const QString& str);
	LineBlockProgress addProgress(qint64 value, qint64 max, qint64 alred);
protected:
	//QString render(RenderFormat fmt, int max_width, RenderOptions ro) const Q_DECL_OVERRIDE;
	LB_DECLARE_DATA(List);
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
