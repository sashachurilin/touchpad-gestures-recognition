#include "TouchpadWidget.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Touchpad Widget");
    app.setOrganizationName("CachyOS");

    TouchpadWidget widget;
    widget.show();
    return app.exec();
}
