#ifndef QX_MAINWINDOW_H
#define QX_MAINWINDOW_H

#include "libqxwidgets_global.h"
#include <QMainWindow>

namespace qx {

class LIBQXWIDGETS_EXPORT MainWindow : public QMainWindow
{
	Q_OBJECT
	using Super = QMainWindow;
public:
	explicit MainWindow(QWidget *parent = nullptr);
protected:
	virtual void readSettings();
	virtual void writeSettings();
	void closeEvent(QCloseEvent *event) override;
	QDockWidget *dockIt2(QWidget* widget, Qt::DockWidgetArea area);
private:
};

} // namespace qx

#endif // QX_MAINWINDOW_H
