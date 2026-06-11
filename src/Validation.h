#pragma once

#include "Board.h"
#include "Bus.h"
#include "Passenger.h"
#include "Platform.h"

#include <optional>

namespace Validation {

struct MovePlan {
    int busIndex = -1;
    int platformIndex = -1;
    int passengersToBoard = 0;
    int targetRow = 0;
    int targetCol = 0;
};

std::optional<MovePlan> validateMove(
    const Board &board,
    const QVector<Bus> &buses,
    const QVector<Platform> &platforms,
    const QVector<Passenger> &passengers,
    int busIndex);

int calculateScore(int passengerCount, int moves, int elapsedSeconds);
int waitingPassengersForColor(const QVector<Passenger> &passengers, const QColor &color);
bool allObjectivesComplete(const QVector<Bus> &buses, const QVector<Passenger> &passengers);

}
