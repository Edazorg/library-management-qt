#include <QApplication>
#include <QWidget>
#include <QLabel>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QWidget w;
    QLabel label("Client placeholder", &w);
    label.move(50, 50);
    w.resize(200, 100);
    w.show();
    return a.exec();
}
