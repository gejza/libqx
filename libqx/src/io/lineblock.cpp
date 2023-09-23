#include "lineblock.h"
#include "lineblockrenderer.h"
#include "printutils.h"
#include "../string/terminal.h"
#include "../string/format.h"

#include <QMultiMap>
#include <QStack>

namespace qx {
namespace io {
using namespace qx::string;

void LineBlockData::render(LineBlockRenderer &rn) const
{
	rn.addMargin(_margin);
	QStack<QString> end;
	//if (fmt == RenderFormat::AnsiEscape) {
		if (_fg_color != Qt::transparent) {
			rn.addEsc(escColor(_fg_color, false));
			end.push(escColorReset());
		}
		if (_bg_color != Qt::transparent) {
			rn.addEsc(escColor(_bg_color, true));
			if (end.isEmpty()) {
				end.push(escColorReset());
			}
		}
		if (_style) {
			if (_style & LineBlock::FS_Bold) {
				rn.addEsc("\u001b[1m");
			}
			if (_style & LineBlock::FS_Underline) {
				rn.addEsc("\u001b[4m");
			}
			if (_style & LineBlock::FS_Reversed) {
				rn.addEsc("\u001b[7m");
			}
			end.push("\u001b[0m");
		}
	//}
	renderInt(rn);
	//ret.append(render(fmt, max_width, ro));
	while (!end.isEmpty()) {
		rn.addEsc(end.pop());
	}
	rn.addMargin(_margin);
	//return ret;
}

LineBlock::LineBlock(LineBlockData *d)
{
	Q_ASSERT(d != nullptr);
	_d = d;
	_d->ref();
}

QString LineBlock::toString(RenderFormat fmt, int max_width, RenderOptions ro) const
{
	LineBlockRenderer rn;
	rn._colored = fmt == RenderFormat::AnsiEscape;
	_d->render(rn);
	return rn.str();
}

/*QString LineBlock::renderAttr(const QString &str) const
{
	if (_d->_fg_color != Qt::transparent || _d->_bg_color != Qt::transparent) {
		QString ret;
		if (_d->_fg_color != Qt::transparent) {
			ret += escColor(_d->_fg_color, false);
		}
		if (_d->_bg_color != Qt::transparent) {
			ret += escColor(_d->_bg_color, true);
		}
		return ret + str + escColorReset();
	}
	return str;
}*/

/*QString LineBlockList::render(RenderFormat fmt, int width, RenderOptions ro) const
{
	QMultiMap<int,int> pp;
	QList<int> sizes;
	int as = width;
	for (int i=0;i < d_ptr()->childs.count();++i) {
		pp.insert(-d_ptr()->childs.at(i)->_priority, i);
		int ms = LineBlock(d_ptr()->childs.at(i)).minimumSize();
		sizes.append(ms);
		as -= ms;
		if (i > 0) {
			as -= qMax(d_ptr()->childs.at(i)->_margin, d_ptr()->childs.at(i-1)->_margin);
		}
	}
	if (as > 0) {
		for (int i : pp.values()) {
			int pf = d_ptr()->childs.at(i)->sizeFix(sizes.at(i)+as);
			if (pf != sizes.at(i)) {
				as -= pf - sizes.at(i);
				sizes[i] = pf;
			}
			Q_ASSERT(as >= 0);
			if (as <= 0) {
				break;
			}
		}
	}
	QString ret;
	for (int i=0;i < d_ptr()->childs.count();++i) {
		if (i > 0) {
			addIndent(ret, qMax(d_ptr()->childs.at(i)->_d->_margin, d_ptr()->childs.at(i-1)->_d->_margin));
		}
		ret.append(d_ptr()->childs.at(i)->toString(fmt, sizes.at(i), ro));
	}
	return ret;
}*/


/*int LineBlockList::minimumSize() const
{
	int ms = 0;
	for (int i=0;i < childs.count();++i) {
		ms += childs.at(i)->minimumSize();
		if (i > 0) {
			ms += qMax(childs.at(i)->_d->_margin, childs.at(i-1)->_d->_margin);
		}
	}
	return ms;
}*/

LineBlockList LineBlockList::addList()
{
	return addBlock<LineBlockList>();
}

LineBlockString LineBlockList::addString(const QString &str)
{
	auto ret = addBlock<LineBlockString>(str);
	return ret;
}

LineBlockString LineBlockList::addString(Qt::GlobalColor c)
{
	auto ret = addBlock<LineBlockString>();
	ret.setForegroundColor(c);
	return ret;
}

LineBlockString LineBlockList::addString(Qt::GlobalColor c, const QString &str)
{
	auto ret = addBlock<LineBlockString>(str);
	ret.setForegroundColor(c);
	return ret;
}

LineBlockProgress LineBlockList::addProgress(qint64 value, qint64 max, qint64 alred)
{
	return addBlock<LineBlockProgress>(value, max, alred);
}

void LineBlockStringData::renderInt(LineBlockRenderer &rn) const
{
	rn.addStr(str);
}

void LineBlockProgressData::renderInt(LineBlockRenderer &rn) const
{
    int width = 80;
    rn.addStr(string::formatProgressBar(100 * (_alred-_min) / (_max-_min), 100 * (_val-_min) / (_max-_min), width));
}

void LineBlockListData::renderInt(LineBlockRenderer &rn) const
{
	for (int i=0;i < childs.count();++i) {
		childs.at(i)->render(rn);
	}
}



/*
QString LineBlockProgress::render(LineBlock::RenderFormat, int width, RenderOptions) const
{
	return formatProgressBar(100 * (_alred-_min) / (_max-_min), 100 * (_val-_min) / (_max-_min), width);
}

QString LineBlockString::render(LineBlock::RenderFormat fmt, int max_width, RenderOptions) const
{
	Q_ASSERT(max_width >= d_ptr()->str.size());
	return d_ptr()->str;
}
*/

} // namespace io
} // namespace qx
