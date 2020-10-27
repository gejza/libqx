#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qx/mainwindow.h>

namespace qx {
class ConsoleTrait;
}

class MainWindow : public qx::MainWindow
{
	Q_OBJECT

	using Super = qx::MainWindow;
public:
	MainWindow(qx::ConsoleTrait* trait, QWidget *parent = nullptr);
	~MainWindow();
private:
};
#endif // MAINWINDOW_H
