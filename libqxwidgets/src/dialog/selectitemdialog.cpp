#include "selectitemdialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>

namespace qx {
namespace dialog {

SelectItemDialog::SelectItemDialog(QWidget *parent)
	: Super(parent)
{
	QFormLayout *mainLayout = new QFormLayout;
	combo = new QComboBox(this);
	 mainLayout->addRow(tr("&Item:"), combo);

//	 if (!label)
//		 label = new QLabel(QInputDialog::tr("Enter a value:"), q);
// #ifndef QT_NO_SHORTCUT
//	 label->setBuddy(inputWidget);
// #endif
//	 label->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
	 auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, this);
	 connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
	 connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

	 //mainLayout = new QVBoxLayout(q);
	 mainLayout->setSizeConstraint(QLayout::SetMinAndMaxSize);
	 //mainLayout->addWidget(label);
	 //mainLayout->addWidget(inputWidget);
	 mainLayout->addWidget(buttonBox);
	 setLayout(mainLayout);
}

void SelectItemDialog::addItem(const QString &text, const QVariant &userData)
{
     combo->addItem(text, userData);
}

void SelectItemDialog::addItems(const QStringList &items)
{
     for (auto i : items) {
         addItem(i, i);
     }
}

QVariant SelectItemDialog::currData() const
{
	return combo->currentData();
}


} // namespace dialog
} // namespace qx
