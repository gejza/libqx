#ifndef QX_HTMLFORMATER_H
#define QX_HTMLFORMATER_H

#include "libqx_global.h"

#include <QTextStream>

QT_FORWARD_DECLARE_CLASS(QColor)

namespace qx {

class LIBQX_EXPORT HtmlFormater : public QTextStream
{
	using Super = QTextStream;
public:
	explicit HtmlFormater(QString* out);
	void finishSpan();
	HtmlFormater& setColor(const QColor& c);
private:
	uint span_cnt = 0;
};

} // namespace qx

#endif // QX_HTMLFORMATER_H
