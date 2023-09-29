#ifndef QX_UI_COLLAPSIBLEWIDGET_H
#define QX_UI_COLLAPSIBLEWIDGET_H

#include "../libqxwidgets_global.h"
#include <QWidget>
#include <QFrame>
#include <QGridLayout>
#include <QParallelAnimationGroup>
#include <QScrollArea>
#include <QToolButton>

class QStyleOptionGroupBox;

namespace qx {
namespace ui {

class LIBQXWIDGETS_EXPORT CollapsibleWidget : public QWidget
{
    Q_OBJECT
    using Super = QWidget;
public:
    Q_INVOKABLE explicit CollapsibleWidget(QWidget *parent = nullptr);

    // set layout of content
    void setContentLayout(QLayout& contentLayout);

    // update animations and their heights
    void updateHeights();

    Q_SLOT void toggle(bool expanded);
    Q_SIGNAL void expandedChanged(bool expanded);
protected:
#if 0
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void initStyleOption(QStyleOptionGroupBox *option) const;
#endif
private:
    QGridLayout* mainLayout;
    QToolButton* toggleButton;
    QFrame* headerLine;
    QScrollArea* contentArea;

    QParallelAnimationGroup* toggleAnimation;
    int animationDuration = 250;
    int collapsedHeight;
    bool isExpanded = false;
    bool overCheckBox = false;
};

} // namespace ui
} // namespace qx

#endif // QX_UI_COLLAPSIBLEWIDGET_H
