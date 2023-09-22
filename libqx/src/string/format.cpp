#include "format.h"
#include "../assert.h"

#include <QString>
#include <QLocale>
#include <QCoreApplication>
#include <QTime>

#define tr(args...) QCoreApplication::translate(__PRETTY_FUNCTION__, args)

namespace qx {
namespace string {

QString fileSizeToString(qint64 size)
{
    return QLocale().formattedDataSize(size);
}

QString nsecsToString(qint64 t)
{
    if (t < 1000) {
        return tr("%1ns").arg(t);
    }
    if (t < 10000) {
        return tr("%1us").arg(t / 1000.f);
    }
    t = t / 1000;
    if (t < 1000) {
        return tr("%1us").arg(t);
    }
    if (t < 10000) {
        return tr("%1ms").arg(t / 1000.f);
    }
    t = t / 1000;
    if (t < 1000) {
        return tr("%1ms").arg(t);
    }
    if (t < 10000) {
        return tr("%1s").arg(t / 1000.f);
    }
    QString ret;
    if (t > (24*60*60*1000)) {
        ret = tr("%1d ").arg(t / (24*60*60*1000));
        t = t % (24*60*60*1000);
    }
    ret += QTime::fromMSecsSinceStartOfDay(t).toString();
    return ret;
}

QString msecsToString(qint64 t)
{
    return nsecsToString(t * 1000000);
}

QString secsToString(qint64 t)
{
    return msecsToString(t * 1000);
}

QString timeToString(qint64 t, TimeUnit unit)
{
    switch (unit) {
    case TimeUnit::NanoSeconds:
        return nsecsToString(t);
    case TimeUnit::MiliSeconds:
        return msecsToString(t);
    case TimeUnit::Seconds:
        return secsToString(t);
    }
    QX_UNREACHABLE();
}

QString avgToString(int n, qint64 t, TimeUnit tu)
{
    if (!n) {
        return qsl("nan");
    }
    return timeToString(t / n, tu);
}

QString percentToString(qint64 v, qint64 tot)
{
    if (!tot) {
        return qsl("nan");
    }
    qint64 p = v * 100 / tot;
    if (p < 10) {
        return QString("%1%2").arg(v * 100. / tot).arg(QLocale().percent());
    }
    return QString("%1%2").arg(p).arg(QLocale().percent());
}

QString printable(const QByteArray &data)
{
    QString ret;
    //return QString::fromLatin1(data);
    for (auto it=data.begin();it != data.end();++it) {
        QChar c(*it);
        if (c.isPrint()) {
            ret.append(c);
        }
        else {
            unsigned int ii = *it;
            ret.append(QString("\\%1").arg(ii));
        }
    }
    return ret;
}

} // namespace string
} // namespace qx
