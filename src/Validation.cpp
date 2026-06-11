#include "Validation.h"

#include <algorithm>

namespace {
QString key(const QColor &color)
{
    return color.name(QColor::HexRgb).toLower();
}

bool sameColor(const QColor &left, const QColor &right)
{
    return key(left) == key(right);
}

bool busOccupies(const Bus &bus, int row, int col)
{
    const QVector<Cell> cells = bus.cells();
    return std::any_of(cells.cbegin(), cells.cend(), [row, col](const Cell &cell) {
        return cell.row == row && cell.col == col;
    });
}

bool pathContains(const QVector<Cell> &path, const Platform &platform)
{
    return std::any_of(path.cbegin(), path.cend(), [&platform](const Cell &cell) {
        return cell.row == platform.row && cell.col == platform.col;
    });
}
}

namespace Validation {

std::optional<MovePlan> validateMove(
    const Board &board,
    const QVector<Bus> &buses,
    const QVector<Platform> &platforms,
    const QVector<Passenger> &passengers,
    int busIndex)
{
    if (busIndex < 0 || busIndex >= buses.size()) {
        return std::nullopt;
    }

    const Bus &bus = buses[busIndex];
    if (bus.status != BusStatus::Parked) {
        return std::nullopt;
    }

    const int waiting = waitingPassengersForColor(passengers, bus.color);
    if (waiting <= 0) {
        return std::nullopt;
    }

    QVector<Cell> path;
    const QVector<Cell> busCells = bus.cells();
    const Cell delta = bus.step();
    Cell cursor = busCells.last();
    cursor.row += delta.row;
    cursor.col += delta.col;

    while (board.contains(cursor.row, cursor.col)) {
        const bool blocked = std::any_of(buses.cbegin(), buses.cend(), [&bus, &cursor](const Bus &other) {
            return other.id != bus.id && other.status != BusStatus::Removed && busOccupies(other, cursor.row, cursor.col);
        });
        if (blocked) {
            return std::nullopt;
        }

        path.push_back(cursor);
        cursor.row += delta.row;
        cursor.col += delta.col;
    }

    const auto platformIt = std::find_if(platforms.cbegin(), platforms.cend(), [&bus, &path](const Platform &platform) {
        return platform.isFree() && sameColor(platform.color, bus.color) && pathContains(path, platform);
    });

    if (platformIt == platforms.cend()) {
        return std::nullopt;
    }

    const int platformIndex = int(platformIt - platforms.cbegin());
    const int boarded = std::min(bus.capacity, waiting);
    if (boarded <= 0 || boarded > bus.capacity) {
        return std::nullopt;
    }

    int targetRow = platformIt->row;
    int targetCol = platformIt->col;
    const Cell step = bus.step();
    targetRow -= step.row * (bus.length() - 1);
    targetCol -= step.col * (bus.length() - 1);

    return MovePlan{busIndex, platformIndex, boarded, targetRow, targetCol};
}

int calculateScore(int passengerCount, int moves, int elapsedSeconds)
{
    const int base = passengerCount * 100;
    const int movePenalty = moves * 8;
    const int timePenalty = elapsedSeconds * 2;
    return std::max(0, base - movePenalty - timePenalty);
}

int waitingPassengersForColor(const QVector<Passenger> &passengers, const QColor &color)
{
    return int(std::count_if(passengers.cbegin(), passengers.cend(), [&color](const Passenger &passenger) {
        return !passenger.boarded && sameColor(passenger.color, color);
    }));
}

bool allObjectivesComplete(const QVector<Bus> &buses, const QVector<Passenger> &passengers)
{
    const bool allBusesRemoved = std::all_of(buses.cbegin(), buses.cend(), [](const Bus &bus) {
        return bus.status == BusStatus::Removed;
    });
    const bool allPassengersBoarded = std::all_of(passengers.cbegin(), passengers.cend(), [](const Passenger &passenger) {
        return passenger.boarded;
    });
    return allBusesRemoved && allPassengersBoarded;
}

}
