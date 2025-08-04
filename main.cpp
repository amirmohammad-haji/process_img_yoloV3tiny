#include <QApplication>
#include "process_image.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    process_image window;
    window.show();
    return app.exec();
}
