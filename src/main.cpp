#include "controller.hpp"
#include "window.hpp"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    application.setApplicationName(QStringLiteral("Canastas Solidarias Arequipa"));
    canastas::Window window;
    const canastas::Controller controller(window);
    window.show();
    return application.exec();
}
