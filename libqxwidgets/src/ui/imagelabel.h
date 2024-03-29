#ifndef QX_UI_IMAGELABEL_H
#define QX_UI_IMAGELABEL_H

#include "../libqxwidgets_global.h"

#include <QLabel>

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT ImageLabel : public QLabel
{
    Q_OBJECT
    Q_PROPERTY(QUrl imageUrl READ imageUrl WRITE setImageUrl)
    using Super = QLabel;
public:
    explicit ImageLabel(QWidget *parent = nullptr);
    void setImageUrl(const QUrl &url);
    QUrl imageUrl() const { return m_url; }

    void setMinimized(bool min);
    void setOriginPixmap(const QPixmap &p);

    Q_SIGNAL void resized();
    // QWidget interface
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    bool m_minimzed = true;
    QPixmap m_pix;
    QUrl m_url;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_IMAGELABEL_H
