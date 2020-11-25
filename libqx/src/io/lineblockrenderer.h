#ifndef QX_IO_LINEBLOCKRENDERER_H
#define QX_IO_LINEBLOCKRENDERER_H

#include "../libqx_global.h"
#include <QString>

namespace qx {
namespace io {

class LIBQX_EXPORT LineBlockRenderer
{
public:
	LineBlockRenderer();
	void addEsc(const QString& esc);
	void addStr(const QString& str);
	void addMargin(int n);

	const QString str() const {return out;}

	bool _colored = true;
private:
	QString out;
	int _margin = 0;
};

} // namespace io
} // namespace qx

#endif // QX_IO_LINEBLOCKRENDERER_H
