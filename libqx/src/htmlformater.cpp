#include "htmlformater.h"

#include <QColor>

namespace qx {

HtmlFormater::HtmlFormater(QString *out)
	: Super(out)
{

}

void HtmlFormater::finishSpan()
{
	while (span_cnt) {
		*this << "</span>";
		span_cnt--;
	}
}

HtmlFormater &HtmlFormater::setColor(const QColor &c)
{
	finishSpan();
	*this << "<span style='color:" << c.name() << "'>";
	span_cnt++;
	return *this;
}

} // namespace qx
