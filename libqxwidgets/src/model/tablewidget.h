#ifndef QX_UI_TABLEWIDGET_H
#define QX_UI_TABLEWIDGET_H

#include "../ui/widget2.h"

QT_FORWARD_DECLARE_CLASS(QAbstractProxyModel)
QT_FORWARD_DECLARE_CLASS(QTableView)
QT_FORWARD_DECLARE_CLASS(QModelIndex)

namespace qx {
namespace model {
class AbstractTableModel;

class LIBQXWIDGETS_EXPORT TableWidget : public ui::Widget2
{
    Q_OBJECT
    using Super = ui::Widget2;
public:
    explicit TableWidget(QWidget *parent = nullptr);
    void setModel(model::AbstractTableModel* model);
    void setProxyModel(QAbstractProxyModel* proxy);
    void setDefaultProxyModel();
    void readSettings(QSettings& settings) override;
    void writeSettings(QSettings& settings) override;

    QByteArray saveHeaderState() const;
    bool restoreHeaderState(const QByteArray &state);

    Q_SIGNAL void activatedItem(const QModelIndex& idx);
protected:
    QModelIndex mapToSource(const QModelIndex& idx) const;

    QTableView* m_view = nullptr;
    QAbstractProxyModel* m_proxyModel = nullptr;
    model::AbstractTableModel* m_model = nullptr;

};

} // namespace ui
} // namespace qx

#endif // QX_UI_TABLEWIDGET_H
