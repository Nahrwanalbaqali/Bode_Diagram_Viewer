#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.setWindowTitle("Robotics Bode Diagram Viewer");
    w.resize(1000, 800);
    w.show();
    return a.exec();
}