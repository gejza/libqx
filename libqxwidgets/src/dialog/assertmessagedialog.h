#ifndef QX_DIALOG_ASSERTMESSAGEDIALOG_H
#define QX_DIALOG_ASSERTMESSAGEDIALOG_H

#include "../libqxwidgets_global.h"
#include <QDialog>

class QLabel;

namespace qx {
class MessageContext;
namespace ui {
class CollapsibleWidget;
}
namespace dialog {

class LIBQXWIDGETS_EXPORT AssertMessageDialog : public QDialog
{
    using Super = QDialog;
public:
    AssertMessageDialog(QWidget *parent = nullptr);
    void setCondition(const QString& c);
    void setText(const QString& t);
    void setContext(const qx::MessageContext& ctx);
protected:
    void updateSize();
private:
    QLabel* m_cond = nullptr;
    QLabel* m_text = nullptr;
    qx::ui::CollapsibleWidget* m_context = nullptr;
};

} // namespace dialog
} // namespace qx

#endif // QX_DIALOG_ASSERTMESSAGEDIALOG_H


