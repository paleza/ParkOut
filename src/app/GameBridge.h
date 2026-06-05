#pragma once

#include <QObject>
#include <QString>

#include "../controller/GameController.h"

class GameBridge : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int boardRows READ boardRows NOTIFY stateChanged)
    Q_PROPERTY(int boardCols READ boardCols NOTIFY stateChanged)
    Q_PROPERTY(int moveCount READ moveCount NOTIFY stateChanged)
    Q_PROPERTY(int passengerCount READ passengerCount NOTIFY stateChanged)

public:

    explicit GameBridge(QObject *parent = nullptr);

    int boardRows() const;
    int boardCols() const;
    int moveCount() const;

    Q_INVOKABLE void loadLevel(int levelNumber);

    Q_INVOKABLE bool undo();
    Q_INVOKABLE bool moveBus(int busId);

    Q_INVOKABLE int busCount() const;
    Q_INVOKABLE int busRow(int index) const;
    Q_INVOKABLE int busCol(int index) const;
    Q_INVOKABLE int busSize(int index) const;
    Q_INVOKABLE int busId(int index) const;
    Q_INVOKABLE QString busColor(int index) const;
    Q_INVOKABLE int platformCount() const;
    Q_INVOKABLE int platformRow(int index) const;
    Q_INVOKABLE int platformCol(int index) const;
    Q_INVOKABLE int passengerCount() const;
    Q_INVOKABLE QString passengerColor(int index) const;
    Q_INVOKABLE bool isVictory() const;
    Q_INVOKABLE bool busDeparted(int index) const;
    Q_INVOKABLE QString firstPassengerColor() const;

signals:

    void stateChanged();

private:

    GameController* controller;
};