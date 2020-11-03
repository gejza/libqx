#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qx/mainwindow.h>

namespace qx {
namespace io {
class ConsoleTrait;
}
}

class MainWindow : public qx::MainWindow
{
	Q_OBJECT

	using Super = qx::MainWindow;
public:
	MainWindow(qx::io::ConsoleTrait* trait, QWidget *parent = nullptr);
	~MainWindow();
private:
};
#endif // MAINWINDOW_H
