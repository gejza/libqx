#include "tablewidget.h"
#include "styleddelegate.h"

#include <qx/model/abstractmodel.h>

#include <QVBoxLayout>
#include <QSortFilterProxyModel>
#include <QTableView>
#include <QHeaderView>
#include <QMenu>
#include <QSettings>

namespace qx {
namespace model {

TableWidget::TableWidget(QWidget* parent)
    : Super(parent)
{
    m_view = new QTableView(this);
    m_view->setItemDelegate(new StyledDelegate(this));
    //m_view->setEditTriggers(QAbstractItemView::AllEditTriggers);
    m_view->setAlternatingRowColors(true);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    //view->horizontalHeader()->setCascadingSectionResizes(true);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->verticalHeader()->setVisible(false);

    m_view->horizontalHeader()->setSectionsMovable(true);
    m_view->horizontalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_view->horizontalHeader(), &QHeaderView::customContextMenuRequested, this, [this](const QPoint& p){
        QHeaderView* header_view = m_view->horizontalHeader();
        QMenu m;
        for (int i = 0; i < header_view->count(); i++) {
            QAction* act = m.addAction(header_view->model()->headerData(i, Qt::Horizontal, Qt::DisplayRole).toString());
            act->setData(i);
            act->setCheckable(true);
            act->setChecked(!header_view->isSectionHidden(i));
        }
        QAction* a = m.exec(header_view->mapToGlobal(p));
        if (a) {
            header_view->setSectionHidden(a->data().toInt(), !a->isChecked());
        }
    });

    //ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    //connect(ui->tableView, &QWidget::customContextMenuRequested, this, &PlaylistWidget::onPlaylistContextMenu);

    layout->addWidget(m_view);

    connect(m_view, &QTableView::activated, this, [this](const QModelIndex& idx){
        if (idx.isValid()) {
            const auto idxs = m_proxyModel ? m_proxyModel->mapToSource(idx) : idx;
            emit activatedItem(idxs);
        }
    });
}

void TableWidget::setModel(model::AbstractTableModel* model)
{
    assert(m_model != model);
    if (m_model) {
        delete m_model;
    }
    m_model = model;
    if (m_proxyModel) {
        m_proxyModel->setSourceModel(m_model);
    }
    else {
        m_view->setModel(m_model);
    }
}

void TableWidget::setProxyModel(QAbstractProxyModel* proxy)
{
    if (m_proxyModel == proxy) {
        return;
    }
    if (m_proxyModel) {
        m_proxyModel->deleteLater();
    }
    m_proxyModel = proxy;
    m_view->setSortingEnabled(m_proxyModel != nullptr);
    if (m_proxyModel) {
        m_view->setModel(m_proxyModel);
        m_proxyModel->setSourceModel(m_model);
    } else {
        m_view->setModel(m_model);
    }
}

void TableWidget::setDefaultProxyModel()
{
    setProxyModel(new QSortFilterProxyModel(this));
}

QByteArray TableWidget::saveHeaderState() const
{
    return m_view->horizontalHeader()->saveState();
}

bool TableWidget::restoreHeaderState(const QByteArray& state)
{
    return m_view->horizontalHeader()->restoreState(state);
}

void TableWidget::readSettings(QSettings& settings)
{
    Super::readSettings(settings);
    const QByteArray hst = settings.value("headerState", QByteArray()).toByteArray();
    if (!hst.isEmpty()) {
        m_view->horizontalHeader()->restoreState(hst);
    }
}

void TableWidget::writeSettings(QSettings& settings)
{
    Super::writeSettings(settings);
    settings.setValue("headerState", saveHeaderState());
}

} // namespace ui
} // namespace qx




