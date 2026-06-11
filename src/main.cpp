#include "GameController.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QLibraryInfo>
#include <QQmlError>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStringList>
#include <QTextStream>
#include <QUrl>

#ifndef QML_SOURCE_DIR
#define QML_SOURCE_DIR ""
#endif

#ifndef QT_QML_IMPORT_DIR
#define QT_QML_IMPORT_DIR ""
#endif

namespace {
QStringList mainQmlCandidates()
{
    return {
        QStringLiteral(QML_SOURCE_DIR "/Main.qml"),
        QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("../qml/Main.qml"),
        QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("../../qml/Main.qml"),
        QDir::current().absoluteFilePath("qml/Main.qml"),
        QDir::current().absoluteFilePath("../qml/Main.qml")
    };
}

QUrl findMainQml()
{
    for (const QString &path : mainQmlCandidates()) {
        if (QFileInfo::exists(path)) {
            return QUrl::fromLocalFile(QFileInfo(path).absoluteFilePath());
        }
    }

    return {};
}

void logQmlMessage(const QString &message)
{
    QFile file(QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("qml-load-errors.log"));
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << message << '\n';
    }
    qWarning().noquote() << message;
}
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QCoreApplication::setOrganizationName("Codex");
    QCoreApplication::setApplicationName("CarJamQt6");

    GameController game;
    QQmlApplicationEngine engine;
    engine.addImportPath(QLibraryInfo::path(QLibraryInfo::QmlImportsPath));
    engine.addImportPath(QDir(QLibraryInfo::path(QLibraryInfo::PrefixPath)).absoluteFilePath("qml"));
    if (QFileInfo::exists(QStringLiteral(QT_QML_IMPORT_DIR))) {
        engine.addImportPath(QStringLiteral(QT_QML_IMPORT_DIR));
    }
    engine.rootContext()->setContextProperty("game", &game);
    QObject::connect(&engine, &QQmlApplicationEngine::warnings, [](const QList<QQmlError> &warnings) {
        for (const QQmlError &warning : warnings) {
            logQmlMessage(warning.toString());
        }
    });

    engine.load(QUrl(QStringLiteral("qrc:/CarJam/qml/Main.qml")));

    if (engine.rootObjects().isEmpty()) {
        const QUrl mainQml = findMainQml();
        if (!mainQml.isValid()) {
            qWarning() << "Main.qml nao encontrado. Caminhos testados:" << mainQmlCandidates();
            return -1;
        }

        engine.load(mainQml);
    }

    if (engine.rootObjects().isEmpty()) {
        qWarning() << "Falha ao carregar Main.qml";
        return -1;
    }

    return app.exec();
}
