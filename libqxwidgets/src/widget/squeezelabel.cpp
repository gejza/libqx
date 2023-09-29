#include "squeezelabel.h"

namespace qx {
namespace widget {

SqueezeLabel::SqueezeLabel(QWidget *parent)
    : Super(parent)
{
    setPixmap(QPixmap(QString(":/image/freevideo.png")));
}

void SqueezeLabel::paintEvent(QPaintEvent *event)
{
    if (m_squeezedTextCache != text()) {
        m_squeezedTextCache = text();
        QFontMetrics fm = fontMetrics();

        if (fm.horizontalAdvance(m_squeezedTextCache) > contentsRect().width()) {
            setText("Elided: " + fm.elidedText(text(), Qt::ElideMiddle, width()));
        }
    }

    Super::paintEvent(event);
}

} // namespace widget
} // namespace qx
