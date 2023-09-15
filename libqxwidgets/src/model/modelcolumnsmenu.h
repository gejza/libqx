#ifndef QX_MODEL_MODELCOLUMNSMENU_H
#define QX_MODEL_MODELCOLUMNSMENU_H

#include "../libqxwidgets_global.h"
#include <QMenu>

QT_FORWARD_DECLARE_CLASS(QHeaderView)

namespace qx {
namespace model {

class LIBQXWIDGETS_EXPORT ModelColumnsMenu : public QMenu {
    using Super = QMenu;
public:
    explicit ModelColumnsMenu(QHeaderView* parent);
    //explicit NonClosableMenu(QWidget* parent = nullptr);
    //explicit NonClosableMenu(const QString& title, QWidget* parent = nullptr);

private slots:
    void prepareMenu();
    void actionTriggered(bool toggle);

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QHeaderView* header();
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_MODELCOLUMNSMENU_H
