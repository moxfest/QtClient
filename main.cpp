#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <weatherclient.h>
#include <QQmlContext>
#include <QtQuickControls2/QtQuickControls2>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    WeatherClient client;

    QQuickStyle::setStyle("Basic");

    // ВАЖНО: в QML ты используешь weatherClient, а здесь ты передаешь как "client"
    // Нужно привести к единому имени:
    engine.rootContext()->setContextProperty("weatherClient", &client);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("TestClient", "Main");

    return app.exec();
}
