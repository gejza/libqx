#include "lineblock.h"
#include "printutils.h"

#include <QMultiMap>
#include <QStack>

namespace qx {
namespace io {

namespace  {
void addIndent(QString& str, int num) {
	while (num-- > 0) {
		str.append(' ');
	}
}
}

QString LineBlock::toString(RenderFormat fmt, int max_width, RenderOptions ro) const
{
	QString ret;
	QStack<QString> end;
	if (fmt == RenderFormat::AnsiEscape) {
		if (_fg_color != Qt::transparent) {
			ret += escColor(_fg_color, false);
			end.push(escColorReset());
		}
		if (_bg_color != Qt::transparent) {
			ret += escColor(_bg_color, true);
			if (end.isEmpty()) {
				end.push(escColorReset());
			}
		}
		if (_style) {
			if (_style & FS_Bold) {
				ret += "\u001b[1m";
			}
			if (_style & FS_Underline) {
				ret += "\u001b[4m";
			}
			if (_style & FS_Reversed) {
				ret += "\u001b[7m";
			}
			end.push("\u001b[0m");
		}
	}
	ret.append(render(fmt, max_width, ro));
	while (!end.isEmpty()) {
		ret.append(end.pop());
	}
	return ret;
}

QString LineBlock::renderAttr(const QString &str) const
{
	if (_fg_color != Qt::transparent || _bg_color != Qt::transparent) {
		QString ret;
		if (_fg_color != Qt::transparent) {
			ret += escColor(_fg_color, false);
		}
		if (_bg_color != Qt::transparent) {
			ret += escColor(_bg_color, true);
		}
		return ret + str + escColorReset();
	}
	return str;
}

QString LineBlockList::render(RenderFormat fmt, int width, RenderOptions ro) const
{
	QMultiMap<int,int> pp;
	QList<int> sizes;
	int as = width;
	for (int i=0;i < childs.count();++i) {
		pp.insert(-childs.at(i)->_priority, i);
		int ms = childs.at(i)->minimumSize();
		sizes.append(ms);
		as -= ms;
		if (i > 0) {
			as -= qMax(childs.at(i)->_margin, childs.at(i-1)->_margin);
		}
	}
	if (as > 0) {
		for (int i : pp.values()) {
			int pf = childs.at(i)->sizeFix(sizes.at(i)+as);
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
	for (int i=0;i < childs.count();++i) {
		if (i > 0) {
			addIndent(ret, qMax(childs.at(i)->_margin, childs.at(i-1)->_margin));
		}
		ret.append(childs.at(i)->toString(fmt, sizes.at(i), ro));
	}
	return ret;
}

int LineBlockList::minimumSize() const
{
	int ms = 0;
	for (int i=0;i < childs.count();++i) {
		ms += childs.at(i)->minimumSize();
		if (i > 0) {
			ms += qMax(childs.at(i)->_margin, childs.at(i-1)->_margin);
		}
	}
	return ms;
}

LineBlockManipulator<LineBlockList> LineBlockList::addList()
{
	return addBlock<LineBlockList>();
}

LineBlockManipulator<LineBlockString> LineBlockList::addString(const QString &str)
{
	auto ret = addBlock<LineBlockString>(str);
	return ret;
}

LineBlockManipulator<LineBlockString> LineBlockList::addString(Qt::GlobalColor c)
{
	auto ret = addBlock<LineBlockString>();
	ret->setForegroundColor(c);
	return ret;
}

LineBlockManipulator<LineBlockString> LineBlockList::addString(Qt::GlobalColor c, const QString &str)
{
	auto ret = addBlock<LineBlockString>(str);
	ret->setForegroundColor(c);
	return ret;
}

LineBlockManipulator<LineBlockProgress> LineBlockList::addProgress(qint64 value, qint64 max, qint64 alred)
{
	return addBlock<LineBlockProgress>(value, max, alred);
}



QString LineBlockProgress::render(LineBlock::RenderFormat, int width, RenderOptions) const
{
	return formatProgressBar(100 * (_alred-_min) / (_max-_min), 100 * (_val-_min) / (_max-_min), width);
}

QString LineBlockString::render(LineBlock::RenderFormat fmt, int max_width, RenderOptions) const
{
	Q_ASSERT(max_width >= str.size());
	return str;
}

} // namespace io
} // namespace qx
