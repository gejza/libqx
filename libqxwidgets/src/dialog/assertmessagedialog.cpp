#include "assertmessagedialog.h"
#include "../ui/collapsiblewidget.h"

#include <qx/assert.h>
#include <qx/system/backtrace.h>

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QLabel>
#include <QStyle>

namespace qx {
namespace dialog {

AssertMessageDialog::AssertMessageDialog(QWidget* parent)
    : Super(parent,
            Qt::Dialog | Qt::MSWindowsFixedSizeDialogHint
                | Qt::MSWindowsFixedSizeDialogHint | Qt::WindowTitleHint
                | Qt::WindowSystemMenuHint
                | Qt::WindowCloseButtonHint)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setWindowTitle(tr("Assert"));
    setModal(true);
    auto* iconLabel = new QLabel(this);
    iconLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto icon = QIcon::fromTheme("emblem-development");
    setWindowIcon(icon);
    iconLabel->setPixmap(icon.pixmap(64));
    iconLabel->setMinimumSize(QSize(64,64));

    m_cond = new QLabel(this);
    m_text = new QLabel(this);
    m_context = new ui::CollapsibleWidget(this);
    m_back = new ui::CollapsibleWidget(this);
    m_back->setWindowTitle(tr("BackTrace"));
    auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok
                                           | QDialogButtonBox::Cancel, this);
    buttonBox->setCenterButtons(style()->styleHint(QStyle::SH_MessageBox_CenterButtons, nullptr, this));
    //buttonBox->setCenterButtons(q->style()->styleHint(QStyle::SH_MessageBox_CenterButtons, nullptr, q));
    QObject::connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    QObject::connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::rejected);

    QGridLayout *grid = new QGridLayout;
    grid->addWidget(iconLabel, 0, 0, 2, 1, Qt::AlignTop);
    grid->addWidget(m_cond, 0, 1, Qt::AlignLeft);
    grid->addWidget(m_text, 1, 1, Qt::AlignLeft);
    grid->addWidget(m_context, 2, 1, Qt::AlignLeft);
    grid->addWidget(m_back, 3, 1, Qt::AlignLeft);
    grid->addWidget(buttonBox, 4, 0, 1, -1, Qt::AlignBottom);
    grid->setRowStretch(3, 1);
    grid->setColumnStretch(1, 1);
    //grid->setSizeConstraint(QLayout::SetNoConstraint);
    setLayout(grid);
    connect(m_context, &ui::CollapsibleWidget::expandedChanged, this, &AssertMessageDialog::updateSize);
    connect(m_back, &ui::CollapsibleWidget::expandedChanged, this, &AssertMessageDialog::updateSize);
}

void AssertMessageDialog::setCondition(const QString& c)
{
    m_cond->setText(tr("<b>%1</b>").arg(c));
    updateSize();
}

void AssertMessageDialog::setText(const QString& t)
{
    m_text->setText(t);
    updateSize();
}

void AssertMessageDialog::setContext(const MessageContext& ctx)
{
    //g->setWindowTitle(res->objectName());
    auto* layout = new QFormLayout;
    layout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    layout->setLabelAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    layout->addRow(tr("Source:"), new QLabel(ctx.file, m_context));
    layout->addRow(tr("Line:"), new QLabel(QString::number(ctx.line), m_context));
    layout->addRow(tr("Function:"), new QLabel(ctx.function, m_context));
    m_context->setContentLayout(*layout);
    layout->activate();
    m_context->setMinimumWidth(layout->totalMinimumSize().width());
    updateSize();
}

void AssertMessageDialog::setBackTrace(const system::BackTrace& bt)
{
    auto* layout = new QVBoxLayout;
    for (int i=0;i < bt.size();++i) {
        layout->addWidget(new QLabel(bt.addrAt(i), m_back));
    }
    m_back->setContentLayout(*layout);
    layout->activate();
    m_back->setMinimumWidth(layout->totalMinimumSize().width());
    updateSize();
}

void AssertMessageDialog::updateSize()
{
    layout()->activate();
    setMinimumSize(layout()->totalMinimumSize());
    resize(layout()->sizeHint() + QSize(200, 10));
}

} // namespace dialog
} // namespace qx
