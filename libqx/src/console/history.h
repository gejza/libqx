#ifndef QX_CONSOLE_HISTORY_H
#define QX_CONSOLE_HISTORY_H

#include "../libqx_global.h"

#include <QString>
#include <QList>
#include <QObject>

class QIODevice;

namespace qx {
namespace console {

class LIBQX_EXPORT History : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString fileName READ fileName WRITE setFile NOTIFY fileNameChanged)
    Q_PROPERTY(int currentLine READ currentLine WRITE setCurrentLine NOTIFY currentLineChanged)
    using Super = QObject;
public:
    using Super::Super;

    void addCommand(const QString& fn);
    void moveHistory(int d);

    bool setFile(const QString& fn);
    QString fileName() const;

    int currentLine() const {return m_historyPos;}
    void setCurrentLine(int line);

    void skipToEnd();

    static QString fileHistoryPath(const QString& fn);

    Q_SIGNAL void fileNameChanged(const QString& fn);
    Q_SIGNAL void currentLineChanged(int line);

    Q_SIGNAL void lineActivated(const QString& cmd);
private:
    QStringList m_history;
    QIODevice* m_historyFile = nullptr;
    int m_historyPos = 0;
};

} // namespace console
} // namespace qx

#endif // QX_CONSOLE_HISTORY_H
