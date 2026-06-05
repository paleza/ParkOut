#include "GameBridge.h"

#include <QDebug>

#include "../persistence/LevelLoader.h"

GameBridge::GameBridge(QObject *parent)
    : QObject(parent),
    controller(nullptr)
{
    auto level =
        LevelLoader::loadLevel(
            "/Users/thiagorodrigues/CLionProjects/ParkOut/src/levels/level_01.json"
            );

    if (!level.has_value())
    {
        qDebug() << "LEVEL NOT LOADED";
        return;
    }

    controller =
        new GameController(
            level.value()
            );

    qDebug() << "BUS COUNT ="
             << controller
                    ->getState()
                    .getBuses()
                    .size();
}

int GameBridge::boardRows() const
{
    if (!controller)
        return 8;

    return controller
        ->getState()
        .getBoard()
        .getRows();
}

int GameBridge::boardCols() const
{
    if (!controller)
        return 8;

    return controller
        ->getState()
        .getBoard()
        .getCols();
}

int GameBridge::moveCount() const
{
    if (!controller)
        return 0;

    return controller
        ->getState()
        .getMoveCount();
}

bool GameBridge::undo()
{
    if (!controller)
        return false;

    bool result =
        controller->undo();

    emit stateChanged();

    return result;
}

bool GameBridge::moveBus(int busId)
{
    if (!controller)
        return false;

    bool result =
        controller->moveBus(busId);

    qDebug()
        << "PASSENGERS LEFT ="
        << controller
               ->getState()
               .getPassengerQueue()
               .countPassengers();

    qDebug()
        << "MOVE RESULT ="
        << result;

    qDebug()
        << "VICTORY ="
        << controller->isVictory();

    emit stateChanged();

    return result;
}

int GameBridge::busCount() const
{
    if (!controller)
        return 0;

    return static_cast<int>(
        controller->getState().getBuses().size()
        );
}

int GameBridge::busRow(int index) const
{
    return controller
        ->getState()
        .getBuses()[index]
        .getPosition()
        .row;
}

int GameBridge::busCol(int index) const
{
    return controller
        ->getState()
        .getBuses()[index]
        .getPosition()
        .col;
}

int GameBridge::busSize(int index) const
{
    return controller
        ->getState()
        .getBuses()[index]
        .getSize();
}

int GameBridge::busId(int index) const
{
    return controller
        ->getState()
        .getBuses()[index]
        .getId();
}

QString GameBridge::busColor(int index) const
{
    auto color =
        controller
            ->getState()
            .getBuses()[index]
            .getColor();

    switch (color)
    {
    case BusColor::Red:
        return "#EF5350";

    case BusColor::Blue:
        return "#42A5F5";

    case BusColor::Green:
        return "#66BB6A";

    case BusColor::Yellow:
        return "#FDD835";
    }

    return "#CCCCCC";
}
void GameBridge::loadLevel(int levelNumber)
{
    QString path =
        QString(
            "/Users/thiagorodrigues/CLionProjects/ParkOut/src/levels/level_%1.json"
            )
            .arg(levelNumber, 2, 10, QChar('0'));

    auto level =
        LevelLoader::loadLevel(
            path.toStdString()
            );

    if (!level.has_value())
    {
        qDebug() << "FAILED TO LOAD LEVEL:" << path;
        return;
    }

    delete controller;

    controller =
        new GameController(
            level.value()
            );

    emit stateChanged();

    qDebug() << "LOADED LEVEL:" << levelNumber;
}
int GameBridge::platformCount() const
{
    if (!controller)
        return 0;

    return static_cast<int>(
        controller->getState()
            .getPlatforms()
            .size()
        );
}

int GameBridge::platformRow(int index) const
{
    return controller
        ->getState()
        .getPlatforms()[index]
        .getPosition()
        .row;
}

int GameBridge::platformCol(int index) const
{
    return controller
        ->getState()
        .getPlatforms()[index]
        .getPosition()
        .col;
}
int GameBridge::passengerCount() const
{
    if (!controller)
        return 0;

    return static_cast<int>(
        controller
            ->getState()
            .getPassengerQueue()
            .getPassengers()
            .size()
        );
}

QString GameBridge::passengerColor(int index) const
{
    auto color =
        controller
            ->getState()
            .getPassengerQueue()
            .getPassengers()[index]
            .getColor();

    switch (color)
    {
    case BusColor::Red:
        return "#EF5350";

    case BusColor::Blue:
        return "#42A5F5";

    case BusColor::Green:
        return "#66BB6A";

    case BusColor::Yellow:
        return "#FDD835";
    }

    return "#CCCCCC";
}
bool GameBridge::isVictory() const
{
    if (!controller)
        return false;

    return controller->isVictory();
}
bool GameBridge::busDeparted(int index) const
{
    if (!controller)
        return false;

    return controller
        ->getState()
        .getBuses()[index]
        .isDeparted();
}
QString GameBridge::firstPassengerColor() const
{
    if (!controller)
        return "";

    const auto& passengers =
        controller
            ->getState()
            .getPassengerQueue()
            .getPassengers();

    if (passengers.empty())
        return "";

    switch (passengers.front().getColor())
    {
    case BusColor::Red:
        return "#EF5350";

    case BusColor::Blue:
        return "#42A5F5";

    case BusColor::Green:
        return "#66BB6A";

    case BusColor::Yellow:
        return "#FDD835";
    }

    return "";
}