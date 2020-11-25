#include "lineblockrenderer.h"

namespace qx {
namespace io {

LineBlockRenderer::LineBlockRenderer()
{

}

void LineBlockRenderer::addEsc(const QString &esc)
{
	if (_colored) {
		out.append(esc);
	}
}

void LineBlockRenderer::addStr(const QString &str)
{
	if (_margin > 0 && !out.isEmpty()) {
		while (_margin-- > 0) {
			out.append(' ');
		}
	}
	out.append(str);
}

void LineBlockRenderer::addMargin(int n)
{
	if (n > _margin) {
		_margin = n;
	}
}

} // namespace io
} // namespace qx
