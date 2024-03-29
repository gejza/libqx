#ifndef QX_GRAPHICS_VIEW_H
#define QX_GRAPHICS_VIEW_H

#include <QGraphicsView>
#include "../libqxwidgets_global.h"

class QRubberBand;

namespace qx {
namespace graphics {

class LIBQXWIDGETS_EXPORT View : public QGraphicsView
{
    Q_OBJECT
    using Super = QGraphicsView;

public:
    using Super::Super;

    Q_SIGNAL void rubberBandRect(const QRectF &rect);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QRubberBand *m_rubberBand = nullptr;
    QPoint m_origin;
};

} // namespace graphics
} // namespace qx

#endif // QX_GRAPHICS_VIEW_H
