#include "mainwindow.h"
#include "lib/journal.h"

#include <QApplication>
#include <QMessageBox>
#include <QDebug>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    try {
        Journal journal("journal.db");
        journal.loadFromDatabase();

        MainWindow window(&journal);
        window.show();

        return app.exec();

    }
    catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Критическая ошибка", e.what());
        return 1;
    }
}