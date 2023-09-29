#ifndef QX_CODE_CODEEDITOR_H
#define QX_CODE_CODEEDITOR_H

#include "../libqxwidgets_global.h"
#include <QPlainTextEdit>
#include <QWidget>

namespace qx {
namespace code {

class CodeEditor;
class SourceHighliter;

class LIBQXWIDGETS_EXPORT LineNumberArea : public QWidget
{
    using Super = QWidget;
public:
    LineNumberArea(CodeEditor *editor);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    CodeEditor *codeEditor;
};

class LIBQXWIDGETS_EXPORT CodeEditor : public QPlainTextEdit
{
    Q_OBJECT

public:
    CodeEditor(QWidget *parent = nullptr);

    void lineNumberAreaPaintEvent(QPaintEvent *event);
    int lineNumberAreaWidth();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateLineNumberAreaWidth(int newBlockCount);
    void updateLineNumberArea(const QRect &rect, int dy);

private:
    QWidget *lineNumberArea;
    SourceHighliter* highlighter = nullptr;
};

} // namespace ui
} // namespace qx

#endif // QX_CODE_CODEEDITOR_H
