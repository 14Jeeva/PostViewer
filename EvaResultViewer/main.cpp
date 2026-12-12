#include "EvaResultViewer.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    EvaResultViewer window;
    window.show();
    return app.exec();
}
