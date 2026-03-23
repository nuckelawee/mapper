#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "Database.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName("ooap");
    app.setApplicationName("mapper");

    if (!Database::initialize()) {
        qCritical("Failed to initialize database");
        return -1;
    }

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("mapper", "Main");

    return app.exec();
}
