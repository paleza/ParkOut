#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "GameBridge.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    GameBridge gameBridge;

    engine.rootContext()->setContextProperty(
        "gameBridge",
        &gameBridge
        );

    engine.load(QUrl::fromLocalFile(
        "/Users/thiagorodrigues/CLionProjects/ParkOut/src/app/qml/Main.qml"
        ));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}