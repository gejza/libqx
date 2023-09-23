#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qx/mainwindow.h>

namespace qx {
namespace console {
class History;
}
}

class MainWindow : public qx::MainWindow
{
	Q_OBJECT

	using Super = qx::MainWindow;
public:
    MainWindow(qx::console::History* history, QWidget *parent = nullptr);
	~MainWindow();
private:
};
#endif // MAINWINDOW_H
