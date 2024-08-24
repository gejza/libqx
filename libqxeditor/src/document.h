#ifndef QX_EDITOR_DOCUMENT_H
#define QX_EDITOR_DOCUMENT_H

#include "libqxeditor_global.h"
#include <QObject>

namespace qx {
namespace editor {

class LIBQXEDITOR_EXPORT Document : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged FINAL)
    Q_PROPERTY(bool isModified READ isModified WRITE setIsModified NOTIFY isModifiedChanged FINAL)
    Q_PROPERTY(bool changedOnDisk READ changedOnDisk WRITE setChangedOnDisk NOTIFY changedOnDiskChanged FINAL)

    using Super = QObject;
public:
    explicit Document(QObject *parent = nullptr);

    QString name() const;
    void setName(const QString &newName);

    virtual QString toolTip() const;

    bool isModified() const;
    void setIsModified(bool newIsModified);

    //QUndoStack* undoStack() const;
    bool changedOnDisk() const;
    void setChangedOnDisk(bool newChangedOnDisk);

    virtual void reload() = 0;
signals:
    void nameChanged();

    void isModifiedChanged();

    void changedOnDiskChanged();

private:
    QString m_name;
    bool m_isModified = false;
    bool m_changedOnDisk = false;
};

class LIBQXEDITOR_EXPORT FileDocument : public Document
{
    Q_OBJECT
    Q_PROPERTY(QString fileName READ fileName WRITE setFileName NOTIFY fileNameChanged FINAL)
    using Super = Document;
public:
    explicit FileDocument(QObject *parent = nullptr);

    QString fileName() const;
    void setFileName(const QString &newFileName);

    QString toolTip() const override;

    void reload() override {}
signals:
    void fileNameChanged();

private:
    QString m_fileName;
};

} // namespace editor
} // namespace qx

#endif // DOCUMENT_H
