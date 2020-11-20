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
	QString out;
};

} // namespace io
} // namespace qx

#endif // QX_IO_LINEBLOCKRENDERER_H
