#include "ColorMixerApp.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    ColorMixerApp w;
    w.show();
    return a.exec();
}