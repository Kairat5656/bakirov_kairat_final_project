#include "main_window.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("StudentProject");
    QApplication::setApplicationName("SimpleNotepad");

    MainWindow window;
    window.show();

    return app.exec();
}
