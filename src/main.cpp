#include "mainwindow.h"
#include "shapedatabase.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    try {
        ShapeDatabase db("shapes.db");
        MainWindow window(db);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Ошибка запуска", e.what());
        return 1;
    }
}
