#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qx/mainwindow.h>

class MainWindow : public qx::MainWindow
{
	Q_OBJECT

	using Super = qx::MainWindow;
public:
	MainWindow(QWidget *parent = nullptr);
	~MainWindow();
private:
};
#endif // MAINWINDOW_H
