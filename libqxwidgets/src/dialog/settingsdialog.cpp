#include "settingsdialog.h"

#include "../ui/settingspanel.h"

#include <qx/utils.h>

#include <QDialogButtonBox>
#include <QEvent>
#include <QGridLayout>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>

namespace qx {
namespace dialog {

SettingsDialog::SettingsDialog(QWidget *parent) :
	Super(parent)
{
	QGridLayout *gridLayout;
	QDialogButtonBox *m_buttonBox;

	resize(1032, 498);
	gridLayout = new QGridLayout(this);
	gridLayout->setObjectName(QStringLiteral("gridLayout"));
	m_listSettings = new QListWidget(this);
	m_listSettings->setObjectName(QStringLiteral("listSettings"));
	m_listSettings->setMinimumSize(QSize(260, 0));
	m_listSettings->setMaximumSize(QSize(260, 16777215));
	m_listSettings->setProperty("showDropIndicator", QVariant(false));
	m_listSettings->setAlternatingRowColors(false);
	m_listSettings->setMovement(QListView::Static);
	m_listSettings->setSelectionRectVisible(false);

	gridLayout->addWidget(m_listSettings, 0, 0, 1, 1);

	m_stackedSettings = new QStackedWidget(this);
	m_stackedSettings->setObjectName(QStringLiteral("stackedSettings"));

	gridLayout->addWidget(m_stackedSettings, 0, 1, 1, 1);

	m_buttonBox = new QDialogButtonBox(this);
	m_buttonBox->setObjectName(QStringLiteral("buttonBox"));
	m_buttonBox->setOrientation(Qt::Horizontal);
	m_buttonBox->setStandardButtons(QDialogButtonBox::Apply|QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

	gridLayout->addWidget(m_buttonBox, 1, 0, 1, 3);

	//retranslateUi(FormSettings);
	connect(m_listSettings, &QListWidget::currentRowChanged, m_stackedSettings, &QStackedWidget::setCurrentIndex);

	m_listSettings->setCurrentRow(-1);
	m_stackedSettings->setCurrentIndex(-1);


	// start

	// Set flags and attributes.
	setWindowFlags(Qt::MSWindowsFixedSizeDialogHint | Qt::Dialog | Qt::WindowSystemMenuHint | Qt::WindowTitleHint);
	setWindowIcon(QIcon::fromTheme("emblem-system"));
	m_btnApply = m_buttonBox->button(QDialogButtonBox::Apply);
	m_btnApply->setEnabled(false);

	// Establish needed connections.
	connect(m_buttonBox, &QDialogButtonBox::accepted, this, &SettingsDialog::saveSettings);
	connect(m_buttonBox, &QDialogButtonBox::rejected, this, &SettingsDialog::cancelSettings);
	connect(m_btnApply, &QPushButton::clicked, this, &SettingsDialog::applySettings);
	//  addSettingsPanel(new SettingsGeneral(&m_settings, this));
	//  addSettingsPanel(new SettingsDatabase(&m_settings, this));
	//  addSettingsPanel(new SettingsGui(&m_settings, this));
	//addSettingsPanel(new SettingsLocalization(this));
	//  addSettingsPanel(new SettingsShortcuts(&m_settings, this));
	//  addSettingsPanel(new SettingsBrowserMail(&m_settings, this));
	//  addSettingsPanel(new SettingsDownloads(&m_settings, this));
	//  addSettingsPanel(new SettingsFeedsMessages(&m_settings, this));
	m_listSettings->setCurrentRow(0);
}

SettingsDialog::~SettingsDialog()
{
	qDebug("Destroying SettingsDialog distance.");
}

void SettingsDialog::saveSettings()
{
	applySettings();
	accept();
}

void SettingsDialog::applySettings()
{
	// Save all settings.
	//m_settings.checkSettings();
	QStringList panels_for_restart;

	foreach (ui::SettingsPanel* panel, m_panels) {
	  if (panel->isDirty()) {
		panel->saveSettings();
	  }

	  if (panel->requiresRestart()) {
		panels_for_restart.append(panel->windowTitle().toLower());
		panel->setRequiresRestart(false);
	  }
	}

	/*if (!panels_for_restart.isEmpty()) {
	  const QStringList changed_settings_description = panels_for_restart.replaceInStrings(QRegExp(QSL("^")), QString::fromUtf8(" • "));
	  const QMessageBox::StandardButton clicked_button = QMessageBox::show(this,
																		  QMessageBox::Question,
																		  tr("Critical settings were changed"),
																		  tr(
																			"Some critical settings were changed and will be applied after the application gets restarted. "
																			"\n\nYou have to restart manually."),
																		  tr("Do you want to restart now?"),
																		  tr("Changed categories of settings:\n%1.").arg(
																			changed_settings_description.join(QSL(",\n"))),
																		  QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);

	  if (clicked_button == QMessageBox::Yes) {
		qApp->restart();
	  }
	}
	*/

	m_btnApply->setEnabled(false);
}

void SettingsDialog::cancelSettings()
{
	QStringList changed_panels;

	foreach (ui::SettingsPanel* panel, m_panels) {
	  if (panel->isDirty()) {
		changed_panels.append(panel->windowTitle().toLower());
	  }
	}

	if (changed_panels.isEmpty()) {
	  reject();
	}
	else {
      const QStringList changed_settings_description = changed_panels.replaceInStrings(QRegularExpression(QSL("^")), QString::fromUtf8(" • "));

//	  if (QMessageBox::show(this,
//						   QMessageBox::Critical,
//						   tr("Some settings are changed and will be lost"),
//						   tr("Some settings were changed and by cancelling this dialog, you would lose these changes."),
//						   tr("Do you really want to close this dialog without saving any settings?"),
//						   tr("Changed categories of settings:\n%1.").arg(changed_settings_description.join(QSL(",\n"))),
//						   QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes) ==
//		  QMessageBox::Yes) {
		reject();
//	  }
	}
}

void SettingsDialog::changeEvent(QEvent *e)
{
	QDialog::changeEvent(e);
	switch (e->type()) {
	case QEvent::LanguageChange:
		//ui->retranslateUi(this);
		break;
	default:
		break;
	}
}

void SettingsDialog::addSettingsPanel(ui::SettingsPanel *panel)
{
    m_listSettings->addItem(new QListWidgetItem(panel->windowIcon(), panel->windowTitle(), m_listSettings));
	m_panels.append(panel);
	m_stackedSettings->addWidget(panel);
	panel->loadSettings();
	connect(panel, &ui::SettingsPanel::settingsChanged, this, [this]() {
		m_btnApply->setEnabled(true);
	});
}

} // namespace dialog
} // namespace qx



