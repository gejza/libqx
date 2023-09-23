#include "history.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>

namespace qx {
namespace console {

void History::addCommand(const QString& cmd) {
    if (cmd.isEmpty()) {
        return;
    }
    if (!m_history.isEmpty() && m_history.last() == cmd) {
        return;
    }
    m_history.append(cmd);
    if (m_historyFile && m_historyFile->isWritable()) {
        m_historyFile->write(cmd.toUtf8());
        m_historyFile->write("\n", 1);
    }
    skipToEnd();
}

bool History::setFile(const QString& fn)
{
    qInfo() << "Set console history file" << fn;
    m_historyFile = new QFile(fn, this);
    if (!m_historyFile->open(QIODevice::ReadWrite|QIODevice::Text)) {
        qWarning() << m_historyFile->errorString();
        delete m_historyFile;
        m_historyFile = nullptr;
        return false;
    }
    else {
        while (1) {
            QByteArray l = m_historyFile->readLine();
            if (l.isEmpty()) {
                break;
            }
            m_history.append(QString::fromUtf8(l).trimmed());
        }
        skipToEnd();
    }
    emit fileNameChanged(fn);
    return true;
}

QString History::fileName() const
{
    auto* f = qobject_cast<QFile*>(m_historyFile);
    return f ? f->fileName() : QString();
}

void History::setCurrentLine(int line)
{
    if (line == m_historyPos)
        return;
    m_historyPos = line;
    emit currentLineChanged(line);
}

void History::moveHistory(int d)
{
    int newPosition = qBound(0, m_historyPos + d, m_history.size());
    if (newPosition == m_historyPos)
        return;
    //hidePrompt();
    if (newPosition < m_history.size()) {
        setCurrentLine(newPosition);
        emit lineActivated(m_history.at(newPosition));
    }
    else {
        emit lineActivated(QString());
    }
}

void History::skipToEnd()
{
    setCurrentLine(m_history.size());
}

QString History::fileHistoryPath(const QString& fn)
{
    /*
    QString p = QStandardPaths::locate(QStandardPaths::AppConfigLocation, fn);
    if (p.isEmpty()) {
        QDir d(QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation));
        return d.absoluteFilePath(fn);
    }
    return p;*/
    QDir d(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));
    return d.absoluteFilePath(fn);
}

} // namespace console
} // namespace qx
