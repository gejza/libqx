#include "resourceselectdialog.h"
#include "ui_resourceselectdialog.h"

#include <QDir>
#include <QDirIterator>
#include <QToolBar>
#include <QDebug>
#include <QImageReader>
#include <QPushButton>
#include <QFileIconProvider>

namespace qx {
namespace dialog {


ResourceSelectDialog::ResourceSelectDialog(QWidget *parent) :
	QDialog(parent),
	ui(new Ui::ResourceSelectDialog)
{
	ui->setupUi(this);
	ui->fileWidget->setFlow(QListView::LeftToRight);
	ui->fileWidget->setWordWrap(true);
	ui->fileWidget->setWrapping(true);
	ui->fileWidget->setUniformItemSizes(true);
	ui->fileWidget->setResizeMode(QListView::Adjust);
	QSize s(320, 240);
	ui->fileWidget->setIconSize(s);
	ui->fileWidget->setGridSize(s + QSize(10, 10));

	QToolBar* tb = new QToolBar();
	QAction* a = tb->addAction("reload");
	connect(a, &QAction::triggered, this, &ResourceSelectDialog::reload);

	layout()->setMenuBar(tb);
	reload();
	connect(ui->dirWidget, &QTreeWidget::currentItemChanged, this, [this](QTreeWidgetItem *item){
		if (item) {
			QString p = item->data(0, ItemPathRole).toString();
			if (!p.isEmpty()) {
				loadImages(p);
			}
		}
	});
	connect(ui->fileWidget, &QListWidget::currentItemChanged, this, &ResourceSelectDialog::updateActions);
	updateActions();
}

ResourceSelectDialog::~ResourceSelectDialog()
{
	delete ui;
}

void ResourceSelectDialog::reload()
{
	ui->dirWidget->clear();
	ui->dirWidget->addTopLevelItem(loadDir(":/"));
	ui->dirWidget->expandAll();
}

QTreeWidgetItem *ResourceSelectDialog::loadDir(const QString &path)
{
	qInfo() << "Load path" << path;
	QTreeWidgetItem* ret = new QTreeWidgetItem();
	ret->setData(0, ItemPathRole, path);
	ret->setToolTip(0, path);
	QDirIterator it(path, QDir::Dirs | QDir::NoSymLinks | QDir::NoDotAndDotDot);
	while (it.hasNext()) {
		it.next();
		if (it.fileInfo().isDir()) {
			QTreeWidgetItem* d1 = loadDir(it.fileInfo().absoluteFilePath());
			d1->setText(0, it.fileName());
			ret->addChild(d1);
			d1->setExpanded(true);
		}
	}
	return ret;
}

void ResourceSelectDialog::loadImages(const QString &path)
{
	ui->fileWidget->clear();
	QDirIterator it(path, QDir::Files | QDir::NoSymLinks | QDir::NoDotAndDotDot);
	while (it.hasNext()) {
		it.next();
		if (it.fileInfo().isFile()) {
			qInfo() << "Find resource" << it.fileInfo().absoluteFilePath();
			QImage img = loadImage(it.fileInfo().absoluteFilePath());
			if (!img.isNull()) {
				QIcon ico(QPixmap::fromImage(img));
				auto* i = new QListWidgetItem(ico, it.fileName());
				i->setData(ItemPathRole, it.fileInfo().absoluteFilePath());
				ui->fileWidget->addItem(i);
			}
            else {
                static QFileIconProvider iconProvider;
                auto* i = new QListWidgetItem(iconProvider.icon(it.fileInfo()), it.fileName());
                i->setData(ItemPathRole, it.fileInfo().absoluteFilePath());
                ui->fileWidget->addItem(i);
            }
		}
	}
	//QListWidgetItem *item
}

QString ResourceSelectDialog::filePath() const
{
	QListWidgetItem *curr = ui->fileWidget->currentItem();
	if (curr) {
		return curr->data(ItemPathRole).toString();
	}
	return QString();
}

QString ResourceSelectDialog::selectResource(QWidget *parent)
{
	ResourceSelectDialog dlg(parent);
	if (dlg.exec()) {
		return dlg.filePath();
	}
	return QString();
}

void ResourceSelectDialog::changeEvent(QEvent *e)
{
	QDialog::changeEvent(e);
	switch (e->type()) {
	case QEvent::LanguageChange:
		ui->retranslateUi(this);
		break;
	default:
		break;
	}
}

void ResourceSelectDialog::updateActions()
{
	ui->buttonBox->button(QDialogButtonBox::Ok)->setEnabled(ui->fileWidget->currentItem() != nullptr);
}

QImage ResourceSelectDialog::loadImage(const QString &path)
{
	QImageReader rdr(path);
	rdr.setScaledSize(QSize(320, 240));
	return rdr.read();
}

} // namespace dialog
} // namespace qx
