#include "document.h"

#include <QFileInfo>

namespace qx {
namespace editor {

Document::Document(QObject *parent)
    : QObject{parent}
{}

QString Document::name() const
{
    return m_name;
}

void Document::setName(const QString &newName)
{
    if (m_name == newName)
        return;
    m_name = newName;
    emit nameChanged();
}

QString Document::toolTip() const
{
    return QString();
}

bool Document::isModified() const
{
    return m_isModified;
}

void Document::setIsModified(bool newIsModified)
{
    if (m_isModified == newIsModified)
        return;
    m_isModified = newIsModified;
    emit isModifiedChanged();
}

bool Document::changedOnDisk() const
{
    return m_changedOnDisk;
}

void Document::setChangedOnDisk(bool newChangedOnDisk)
{
    if (m_changedOnDisk == newChangedOnDisk)
        return;
    m_changedOnDisk = newChangedOnDisk;
    emit changedOnDiskChanged();
}

FileDocument::FileDocument(QObject *parent) : Super(parent)
{

}

QString FileDocument::fileName() const
{
    return m_fileName;
}

void FileDocument::setFileName(const QString &newFileName)
{
    if (m_fileName == newFileName)
        return;
    m_fileName = newFileName;
    emit fileNameChanged();
}

QString FileDocument::toolTip() const
{
    return QFileInfo(m_fileName).absoluteFilePath();
}

} // namespace editor
} // namespace qx
