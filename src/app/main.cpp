#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    engine.load(QUrl::fromLocalFile(
        "/Users/thiagorodrigues/CLionProjects/ParkOut/src/app/qml/Main.qml"
        ));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}