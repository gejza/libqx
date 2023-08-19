#include "aboutpluginsdialog.h"

#include <qx/pluginmanager.h>

#include <QDir>
#include <QGridLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPluginLoader>
#include <QPushButton>
#include <QStringList>
#include <QTreeWidget>
#include <QTreeWidgetItem>


namespace qx {
namespace dialog {

AboutPluginsDialog::AboutPluginsDialog(QWidget *parent) :
    Super(parent),
    label(new QLabel),
    treeWidget(new QTreeWidget),
    okButton(new QPushButton(tr("OK")))
{
    treeWidget->setAlternatingRowColors(false);
    treeWidget->setSelectionMode(QAbstractItemView::NoSelection);
    treeWidget->setColumnCount(1);
    treeWidget->header()->hide();

    okButton->setDefault(true);

    connect(okButton, &QAbstractButton::clicked, this, &QWidget::close);

    QGridLayout *mainLayout = new QGridLayout;
    mainLayout->setColumnStretch(0, 1);
    mainLayout->setColumnStretch(2, 1);
    mainLayout->addWidget(label, 0, 0, 1, 3);
    mainLayout->addWidget(treeWidget, 1, 0, 1, 3);
    mainLayout->addWidget(okButton, 2, 1);
    setLayout(mainLayout);

    interfaceIcon.addPixmap(style()->standardPixmap(QStyle::SP_DirOpenIcon),
                            QIcon::Normal, QIcon::On);
    interfaceIcon.addPixmap(style()->standardPixmap(QStyle::SP_DirClosedIcon),
                            QIcon::Normal, QIcon::Off);
    featureIcon.addPixmap(style()->standardPixmap(QStyle::SP_FileIcon));

    setWindowTitle(tr("Plugin Information"));

    label->setText(tr("Plug & Paint found the following plugins:"));

    for (auto it=qx::PluginManager::begin();it != qx::PluginManager::end();++it) {
        QString fn;
        if (it->type == qx::PluginManager::Object::Type::Plugin) {
            fn = it->fileName;
        }
        else {
            if (!it->object->objectName().isEmpty()) {
                fn = it->object->objectName();
            }
            else {
                fn = it->object->metaObject()->className();
            }
            if (it->type == qx::PluginManager::Object::Type::BuildIn) {
                fn += tr(" (BuildIn)");
            }
            else {
                fn += tr(" (Static Plugin)");
            }
        }
        populateTreeWidget(it->object, fn);
    }
}

void AboutPluginsDialog::populateTreeWidget(QObject *plugin, const QString &text)
{
    auto pluginItem = new QTreeWidgetItem(treeWidget);
    pluginItem->setText(0, text);
    pluginItem->setExpanded(true);

    QFont boldFont = pluginItem->font(0);
    boldFont.setBold(true);
    pluginItem->setFont(0, boldFont);

    /*if (plugin) {
        auto di = qobject_cast<higui::driver::DriverInterface*>(plugin);
        if (di) {
            auto interfaceItem = new QTreeWidgetItem(pluginItem);
            interfaceItem->setText(0, "DriverInterface");
            interfaceItem->setIcon(0, interfaceIcon);
            for (int i=0;i < di->driverCount();++i) {
                auto featureItem = new QTreeWidgetItem(interfaceItem);
                featureItem->setText(0, di->driverInfo(i, higui::driver::DriverInterface::TitleRole).toString());
                featureItem->setIcon(0, di->driverInfo(i, higui::driver::DriverInterface::IconRole).value<QIcon>());

            }
        }
        auto chi = qobject_cast<higui::channel::ChannelInterface*>(plugin);
        if (chi) {
            auto interfaceItem = new QTreeWidgetItem(pluginItem);
            interfaceItem->setText(0, "ChannelInterFace");
            interfaceItem->setIcon(0, interfaceIcon);

            for (int i=0;i < chi->channelCount();++i) {
                auto featureItem = new QTreeWidgetItem(interfaceItem);
                featureItem->setText(0, higui::channel::ChannelInfo(chi->channelInfoData(i)).name());
                featureItem->setIcon(0, higui::channel::ChannelInfo(chi->channelInfoData(i)).icon());
            }
        }
        auto dai = qobject_cast<dash::Interface*>(plugin);
        if (dai) {
            auto interfaceItem = new QTreeWidgetItem(pluginItem);
            interfaceItem->setText(0, "DashInterFace");
            interfaceItem->setIcon(0, interfaceIcon);

            for (int i=0;i < dai->itemCount();++i) {
                auto featureItem = new QTreeWidgetItem(interfaceItem);
                featureItem->setText(0, dai->itemName(i));
                featureItem->setIcon(0, featureIcon);
            }
        }
    }*/
}

} // namespace dialog
} // namespace qx
