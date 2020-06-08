#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qx/mainwindow.h>

#include <qx/ui/consolewidget.h>

class QBoxLayout;

namespace qx { namespace ui { class Widget2; }}

class MainWindow : public qx::MainWindow
{
	Q_OBJECT

	using Super = qx::MainWindow;
public:
	MainWindow(QWidget *parent = nullptr);
	~MainWindow();
	void addMessage();
private:
	qx::ui::Widget2* con;
};
#endif // MAINWINDOW_H
