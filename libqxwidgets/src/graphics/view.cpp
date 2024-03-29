#include "view.h"

#include <QMouseEvent>
#include <QRubberBand>

namespace qx {
namespace graphics {

void View::resizeEvent(QResizeEvent *event)
{
    Super::resizeEvent(event);
    //qxInfo() << "Scene rect" << m_item->boundingRect();
    if (scene()) {
        fitInView(scene()->itemsBoundingRect(), Qt::KeepAspectRatio);
    }
}

void View::mousePressEvent(QMouseEvent *event)
{
    Super::mousePressEvent(event);
    m_origin = event->pos();
    if (!m_rubberBand) {
        m_rubberBand = new QRubberBand(QRubberBand::Rectangle, this);
    }
    m_rubberBand->setGeometry(QRect(m_origin, QSize()));
    m_rubberBand->show();
}

void View::mouseMoveEvent(QMouseEvent *event)
{
    Super::mouseMoveEvent(event);
    m_rubberBand->setGeometry(QRect(m_origin, event->pos()).normalized());
}

void View::mouseReleaseEvent(QMouseEvent *event)
{
    Super::mouseReleaseEvent(event);
    emit rubberBandRect(m_rubberBand->geometry());
    m_rubberBand->hide();
    // determine selection, for example using QRect::intersects()
    // and QRect::contains().
}

} // namespace graphics
} // namespace qx
