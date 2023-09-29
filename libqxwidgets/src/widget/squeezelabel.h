#ifndef QX_WIDGET_SQUEEZELABEL_H
#define QX_WIDGET_SQUEEZELABEL_H

#include "../libqxwidgets_global.h"

#include <QLabel>

namespace qx {
namespace widget {

class LIBQXWIDGETS_EXPORT SqueezeLabel : public QLabel
{
    Q_OBJECT
    //QX_CLASS_CATEGORY
    using Super = QLabel;

public:
    //using Super::Super;
    SqueezeLabel(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event);

private:
    QString m_squeezedTextCache;
};

} // namespace widget
} // namespace qx

#endif // QX_WIDGET_SQUEEZELABEL_H
