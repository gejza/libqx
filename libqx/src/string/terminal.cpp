#include "terminal.h"

#include <QString>

namespace qx {
namespace string {

QString escColor(Qt::GlobalColor c, bool back)
{
    int tc = totermcolor(c);
    if (tc < 0) {
        return QString();
    }
    QString ret("\033[");
    if (tc >= 10) {
        ret += "1;";
    }
    else {
        ret += "0;";
    }
    int cc = (tc % 10) + 30;
    if (back) cc += 10;
    ret += QString::number(cc);
    ret.append('m');
    return ret;
}

QString escColorReset()
{
    return qsl("\033[0m");
}

int totermcolor(Qt::GlobalColor c)
{
    // černá	červená	zelená	žlutá	modrá	fialová	azurová	bílá
    switch (c) {
    case Qt::black: return 0;
    case Qt::white: return 17;
    case Qt::darkGray: return 7;
    case Qt::gray: return 7;
    case Qt::lightGray: return 7;
    case Qt::red: return 11;
    case Qt::green: return 12;
    case Qt::blue: return 14;
    case Qt::cyan: return 16;
    case Qt::magenta: return 15;
    case Qt::yellow: return 13;
    case Qt::darkRed: return 1;
    case Qt::darkGreen: return 2;
    case Qt::darkBlue: return 4;
    case Qt::darkCyan: return 6;
    case Qt::darkMagenta: return 5;
    case Qt::darkYellow: return 3;
    default: return -1;
    };
}

} // namespace string
} // namespace qx
