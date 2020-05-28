#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qx/mainwindow.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public qx::MainWindow
{
	Q_OBJECT

	using Super = qx::MainWindow;
public:
	MainWindow(QWidget *parent = nullptr);
	~MainWindow();
private:
	Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
