#include "assertmessagedialog.h"
#include "qgridlayout.h"
#include "qheaderview.h"
#include "ui_assertmessagedialog.h"

#include "../ui/collapsiblewidget.h"

#include <qx/assert.h>
#include <qx/system/stacktrace.h>

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QStyle>

#include <ranges>

namespace qx {
namespace dialog {

AssertMessageDialog::AssertMessageDialog(QWidget *parent)
    : Super(parent/*,
            Qt::Dialog | Qt::MSWindowsFixedSizeDialogHint | Qt::MSWindowsFixedSizeDialogHint
                | Qt::WindowTitleHint | Qt::WindowSystemMenuHint | Qt::WindowCloseButtonHint*/)
    , ui(new Ui::AssertMessageDialog)
{
    ui->setupUi(this);

    //setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    //setWindowTitle(tr("Assert"));
    //setModal(true);

    //ui->icon->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto icon = QIcon::fromTheme("emblem-development");
    setWindowIcon(icon);
    ui->icon->setPixmap(icon.pixmap(64));
    //ui->icon->setMinimumSize(QSize(64, 64));

    ui->backtrace->setWindowTitle(tr("BackTrace"));
    //buttonBox->setCenterButtons(style()->styleHint(QStyle::SH_MessageBox_CenterButtons, nullptr, this));
    //buttonBox->setCenterButtons(q->style()->styleHint(QStyle::SH_MessageBox_CenterButtons, nullptr, q));
    QObject::connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    QObject::connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::rejected);
    auto *btnKill = ui->buttonBox->addButton(tr("Kill App"), QDialogButtonBox::ActionRole);
    connect(btnKill, &QPushButton::clicked, []() { std::abort(); });

    /*QGridLayout *grid = new QGridLayout;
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
    connect(m_back, &ui::CollapsibleWidget::expandedChanged, this, &AssertMessageDialog::updateSize);*/
}

AssertMessageDialog::~AssertMessageDialog()
{
    delete ui;
}

void AssertMessageDialog::setCondition(const QString& c)
{
    ui->condition->setText(tr("<b>%1</b>").arg(c));
    //updateSize();
}

void AssertMessageDialog::setText(const QString& t)
{
    ui->text->setText(t);
}

void AssertMessageDialog::setContext(const MessageContext& ctx)
{
    //g->setWindowTitle(res->objectName());
    ui->sourcePath->setText(QString("%1:%2").arg(ctx.file).arg(ctx.line));
    ui->function->setText(ctx.function);
    /*auto* layout = new QFormLayout;
    layout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    layout->setLabelAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    layout->addRow(tr("Source:"), new QLabel(ctx.file, m_context));
    layout->addRow(tr("Line:"), new QLabel(QString::number(ctx.line), m_context));
    layout->addRow(tr("Function:"), new QLabel(ctx.function, m_context));
    m_context->setContentLayout(*layout);
    layout->activate();
    m_context->setMinimumWidth(layout->totalMinimumSize().width());
    updateSize();*/
}

void AssertMessageDialog::setBackTrace(const system::BackTrace& bt)
{
    auto *layout = new QGridLayout;
    // )
    //auto even = [](int i) { return 0 == i % 2; };
    //auto square = [](int i) { return i * i; };
    int row = 0;
    for (const auto &s : bt.tofunc(qsl("qx::_assert"))) {
        layout->addWidget(new QLabel(s.module(), ui->backtrace), row, 0);
        layout->addWidget(new QLabel(s.function(), ui->backtrace), row, 1);
        layout->addWidget(new QLabel(s.source(), ui->backtrace), row, 2);
        row++;
    }
    ui->backtrace->setContentLayout(*layout);
    //layout->activate();
    ui->layou->activate();
    //ui->backtrace->setMinimumWidth(layout->totalMinimumSize().width());
    //updateSize();
}

void AssertMessageDialog::updateSize()
{
    /*layout()->activate();
    setMinimumSize(layout()->totalMinimumSize());
    resize(layout()->sizeHint() + QSize(200, 10));*/
}

void AssertMessageDialog::changeEvent(QEvent *e)
{
    Super::changeEvent(e);

    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

} // namespace dialog
} // namespace qx
