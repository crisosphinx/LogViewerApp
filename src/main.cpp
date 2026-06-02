#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("LogViewer");
    QApplication::setApplicationVersion("1.0");

    MainWindow window;
    window.show();

    return QApplication::exec();
}
