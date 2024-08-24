#ifndef QX_EDITOR_EDITOR_H
#define QX_EDITOR_EDITOR_H

#include <QObject>

namespace qx {
namespace editor {

class Document;

class Editor : public QObject
{
    Q_OBJECT
public:
    explicit Editor(QObject *parent = nullptr);

    virtual int documentEditScore(const Document *document) const = 0;

    virtual void setCurrentDocument(Document *document) = 0;

    virtual QWidget* editorWidget() const = 0;
signals:
};

} // namespace editor
} // namespace qx

#endif // QX_EDITOR_EDITOR_H
