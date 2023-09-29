#ifndef QX_DIALOG_ASSERTMESSAGEDIALOG_H
#define QX_DIALOG_ASSERTMESSAGEDIALOG_H

#include "../libqxwidgets_global.h"
#include <QDialog>

class QLabel;

namespace qx {
namespace system {
class BackTrace;
}
class MessageContext;
namespace ui {
class CollapsibleWidget;
}
namespace dialog {

namespace Ui {
class AssertMessageDialog;
}

class LIBQXWIDGETS_EXPORT AssertMessageDialog : public QDialog
{
    using Super = QDialog;
public:
    AssertMessageDialog(QWidget *parent = nullptr);
    ~AssertMessageDialog() override;
    void setCondition(const QString& c);
    void setText(const QString& t);
    void setContext(const qx::MessageContext& ctx);
    void setBackTrace(const system::BackTrace& bt);
protected:
    void updateSize();

protected:
    void changeEvent(QEvent *e) override;

private:
    //QLabel* m_cond = nullptr;
    //QLabel* m_text = nullptr;
    //qx::ui::CollapsibleWidget* m_context = nullptr;
    //qx::ui::CollapsibleWidget* m_back = nullptr;

private:
    Ui::AssertMessageDialog *ui;
};

} // namespace dialog
} // namespace qx

#endif // QX_DIALOG_ASSERTMESSAGEDIALOG_H


