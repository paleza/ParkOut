#pragma once

#include "Bus.h"
#include "Passenger.h"
#include "Platform.h"

#include <QVector>

class GameState {
public:
    QVector<Bus> buses;
    QVector<Passenger> passengers;
    QVector<Platform> platforms;
    int moves = 0;
    int elapsedSeconds = 0;
    int score = 0;
};
