#pragma once

#include "Board.h"
#include "Bus.h"
#include "Passenger.h"
#include "Platform.h"

#include <QString>
#include <QVector>

class Level {
public:
    QString id;
    QString name;
    Board board;
    QVector<Bus> buses;
    QVector<Passenger> passengers;
    QVector<Platform> platforms;
};
