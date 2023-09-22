#include "collapsiblewidget.h"

#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QStyleOptionGroupBox>
#include <QStylePainter>

namespace qx {
namespace ui {

CollapsibleWidget::CollapsibleWidget(QWidget *parent)
    : Super{parent}
{
    toggleButton = new QToolButton(this);
    headerLine = new QFrame(this);
    toggleAnimation = new QParallelAnimationGroup(this);
    contentArea = new QScrollArea(this);
    mainLayout = new QGridLayout(this);

    toggleButton->setStyleSheet("QToolButton {border: none;}");
    toggleButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    toggleButton->setArrowType(Qt::ArrowType::RightArrow);
    toggleButton->setText(windowTitle());
    connect(this, &QWidget::windowTitleChanged, toggleButton, &QToolButton::setText);
    toggleButton->setCheckable(true);
    toggleButton->setChecked(false);

    headerLine->setFrameShape(QFrame::HLine);
    headerLine->setFrameShadow(QFrame::Sunken);
    headerLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Maximum);

    contentArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    contentArea->setMaximumHeight(0);
    contentArea->setMinimumHeight(0);

    // let the entire widget grow and shrink with its content
    toggleAnimation->addAnimation(new QPropertyAnimation(this, "maximumHeight"));
    toggleAnimation->addAnimation(new QPropertyAnimation(this, "minimumHeight"));
    toggleAnimation->addAnimation(new QPropertyAnimation(contentArea, "maximumHeight"));
    connect(toggleAnimation, &QAbstractAnimation::finished, this, [this](){
        emit expandedChanged(isExpanded);
    });

    mainLayout->setVerticalSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    int row = 0;
    mainLayout->addWidget(toggleButton, row, 0, 1, 1, Qt::AlignLeft);
    mainLayout->addWidget(headerLine, row++, 2, 1, 1);
    mainLayout->addWidget(contentArea, row, 0, 1, 3);
    setLayout(mainLayout);

    connect(toggleButton, &QToolButton::toggled, this, &CollapsibleWidget::toggle);
//    QStyleOptionGroupBox box;
//    initStyleOption(&box);
//    collapsedHeight = style()->subControlRect(QStyle::CC_GroupBox, &box, QStyle::SC_GroupBoxCheckBox, this).height();
//    setContentsMargins(0, collapsedHeight, 0, 0);
}

void CollapsibleWidget::setContentLayout(QLayout& contentLayout)
{
   delete contentArea->layout();
   contentArea->setLayout(&contentLayout);
   collapsedHeight = sizeHint().height() - contentArea->maximumHeight();

   updateHeights();
}

void CollapsibleWidget::updateHeights()
{
    int contentHeight = contentArea->layout()->sizeHint().height();
    //int contentHeight = layout()->sizeHint().height();

    for (int i = 0; i < toggleAnimation->animationCount() - 1; ++i)
    {
        QPropertyAnimation* SectionAnimation = static_cast<QPropertyAnimation *>(toggleAnimation->animationAt(i));
        SectionAnimation->setDuration(animationDuration);
        SectionAnimation->setStartValue(collapsedHeight);
        SectionAnimation->setEndValue(collapsedHeight + contentHeight);
    }

    QPropertyAnimation* contentAnimation = static_cast<QPropertyAnimation *>(toggleAnimation->animationAt(toggleAnimation->animationCount() - 1));
    contentAnimation->setDuration(animationDuration);
    contentAnimation->setStartValue(0);
    contentAnimation->setEndValue(contentHeight);

    toggleAnimation->setDirection(isExpanded ? QAbstractAnimation::Forward : QAbstractAnimation::Backward);
    toggleAnimation->start();
}

void CollapsibleWidget::toggle(bool expanded)
{
    toggleButton->setArrowType(expanded ? Qt::ArrowType::DownArrow : Qt::ArrowType::RightArrow);
    toggleAnimation->setDirection(expanded ? QAbstractAnimation::Forward : QAbstractAnimation::Backward);
    toggleAnimation->start();
    isExpanded = expanded;
    headerLine->setVisible(!expanded);
    qDebug() << "MV: toggle: isExpanded " << isExpanded;
}

#if 0
void CollapsibleWidget::paintEvent(QPaintEvent* e)
{
    QStylePainter paint(this);
    QStyleOptionGroupBox option;
    initStyleOption(&option);
    paint.drawComplexControl(QStyle::CC_GroupBox, option);
}

void CollapsibleWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        event->ignore();
        return;
    }
    QStyleOptionGroupBox box;
    initStyleOption(&box);
    auto pressedControl = style()->hitTestComplexControl(QStyle::CC_GroupBox, &box,
                                                       event->position().toPoint(), this);
    if (pressedControl & (QStyle::SC_GroupBoxCheckBox | QStyle::SC_GroupBoxLabel)) {
        overCheckBox = true;
        update(style()->subControlRect(QStyle::CC_GroupBox, &box, QStyle::SC_GroupBoxCheckBox, this));
    } else {
        event->ignore();
    }
}

void CollapsibleWidget::mouseMoveEvent(QMouseEvent* event)
{
    QStyleOptionGroupBox box;
    initStyleOption(&box);
    QStyle::SubControl pressed = style()->hitTestComplexControl(QStyle::CC_GroupBox, &box,
                                                                event->position().toPoint(), this);
    //bool oldOverCheckBox = overCheckBox;
    overCheckBox = (pressed == QStyle::SC_GroupBoxCheckBox || pressed == QStyle::SC_GroupBoxLabel);
    /*if (d->pressedControl == QStyle::SC_GroupBoxCheckBox || d->pressedControl == QStyle::SC_GroupBoxLabel)
        && (overCheckBox != oldOverCheckBox))
        update(style()->subControlRect(QStyle::CC_GroupBox, &box, QStyle::SC_GroupBoxCheckBox, this));*/
    event->ignore();
}

void CollapsibleWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        event->ignore();
        return;
    }
    if (!overCheckBox) {
        event->ignore();
        return;
    }
    QStyleOptionGroupBox box;
    initStyleOption(&box);
    QStyle::SubControl released = style()->hitTestComplexControl(QStyle::CC_GroupBox, &box,
                                                                 event->position().toPoint(), this);
    bool clicked = released == QStyle::SC_GroupBoxLabel || released == QStyle::SC_GroupBoxCheckBox;
    //d->pressedControl = QStyle::SC_None;
    overCheckBox = false;
    if (clicked) {
        toggle(!isExpanded);
    } else {
        update(style()->subControlRect(QStyle::CC_GroupBox, &box, QStyle::SC_GroupBoxCheckBox, this));
    }
}

void CollapsibleWidget::initStyleOption(QStyleOptionGroupBox* option) const
{
    option->initFrom(this);
    option->text = windowTitle();
    option->lineWidth = 1;
    option->midLineWidth = 0;
    option->textAlignment = Qt::AlignLeft; // Qt::Alignment(d->align);

    //option->activeSubControls |= d->pressedControl;
    //QStyle::SC_None;
    //style()->hitTestComplexControl(QStyle::CC_GroupBox, &box,
    //                               event->position().toPoint(), this);
    option->subControls = QStyle::SC_GroupBoxFrame;
    option->state.setFlag(QStyle::State_MouseOver, underMouse());
    option->features |= QStyleOptionFrame::Flat;
    option->subControls |= QStyle::SC_GroupBoxCheckBox;
    option->state |= (isExpanded ? QStyle::State_On : QStyle::State_Off);
    //    if ((d->pressedControl == QStyle::SC_GroupBoxCheckBox
     //        || d->pressedControl == QStyle::SC_GroupBoxLabel) && (d->hover || d->overCheckBox))
    //option->state |= QStyle::State_Sunken;

    if (!option->palette.isBrushSet(isEnabled() ? QPalette::Active :
                                        QPalette::Disabled, QPalette::WindowText))
        option->textColor = QColor(style()->styleHint(QStyle::SH_GroupBox_TextLabelColor,
                                                      option, this));
    option->subControls |= QStyle::SC_GroupBoxLabel;
}
#endif

} // namespace ui
} // namespace qx
