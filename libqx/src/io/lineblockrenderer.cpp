#include "lineblockrenderer.h"

namespace qx {
namespace io {

LineBlockRenderer::LineBlockRenderer()
{

}

void LineBlockRenderer::addEsc(const QString &esc)
{
	out.append(esc);
}

} // namespace io
} // namespace qx
