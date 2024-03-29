#include "imagelabel.h"
#include "qnamespace.h"

#include <qx/task/downloadmanager.h>

//#include <QMovie>

namespace qx {
namespace ui {

ImageLabel::ImageLabel(QWidget *parent)
    : Super{parent}
{
    QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(this->sizePolicy().hasHeightForWidth());
    setSizePolicy(sizePolicy);
    //setMinimumSize(QSize(128, 64));
    //setScaledContents(true);

    setOriginPixmap(QPixmap(QString::fromUtf8(":/image/placeholder-image2.jpg")));
    /*QMovie *movie = new QMovie(":/image/anim.gif");

    setMovie(movie);
    movie->start();*/
    setMinimized(true);
}

void ImageLabel::setImageUrl(const QUrl &url)
{
    m_url = url;
    QByteArray id = qx::task::DownloadManager::instance()->downloadSync(url, true);
    QPixmap pic;
    pic.loadFromData(id);
    //setMinimized(true);
    setOriginPixmap(pic);
    QString html = QString("<img src='data:image/png;base64, %0'>").arg(QString(id.toBase64()));
    setToolTip(html);
    setToolTipDuration(500);
}

void ImageLabel::setMinimized(bool min)
{
    m_minimzed = min;
    //setScaledContents(true);
    if (m_minimzed) {
        setPixmap(m_pix.scaledToHeight(minimumHeight(), Qt::SmoothTransformation));
    } else {
        setPixmap(m_pix);
    }

    resize(pixmap().size());
    emit resized();
}

void ImageLabel::setOriginPixmap(const QPixmap &p)
{
    m_pix = p;
    if (m_minimzed) {
        setPixmap(m_pix.scaledToHeight(minimumHeight(), Qt::SmoothTransformation));
    } else {
        setPixmap(m_pix);
    }
}

void ImageLabel::mousePressEvent(QMouseEvent *event)
{
    Super::mousePressEvent(event);
}

void ImageLabel::mouseReleaseEvent(QMouseEvent *event)
{
    Super::mouseReleaseEvent(event);
    setMinimized(!m_minimzed);
}

} // namespace ui
} // namespace qx
