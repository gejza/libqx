#ifndef QX_MAINWINDOW_H
#define QX_MAINWINDOW_H

#include "libqxwidgets_global.h"
#include <QMainWindow>

class QSettings;

namespace qx {

class LIBQXWIDGETS_EXPORT MainWindow : public QMainWindow
{
	Q_OBJECT
	using Super = QMainWindow;
public:
	explicit MainWindow(QWidget *parent = nullptr);
protected:
	virtual void init();
	virtual void readSettings(QSettings &settings);
	virtual void writeSettings(QSettings &settings);
	void closeEvent(QCloseEvent *event) override;
	QDockWidget *dockIt2(QWidget* widget, Qt::DockWidgetArea area);

    virtual QSettings& appSettings();
private:
};

} // namespace qx

#endif // QX_MAINWINDOW_H
