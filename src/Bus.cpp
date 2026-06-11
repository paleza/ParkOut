#include "Bus.h"

#include <utility>

Bus::Bus(QString idValue, int rowValue, int colValue, int capacityValue, Direction directionValue, QColor colorValue)
    : id(std::move(idValue))
    , row(rowValue)
    , col(colValue)
    , capacity(capacityValue)
    , direction(directionValue)
    , color(colorValue)
{
}

int Bus::length() const
{
    if (capacity <= 4) {
        return 2;
    }
    if (capacity <= 6) {
        return 3;
    }
    if (capacity <= 8) {
        return 4;
    }
    return 5;
}

Cell Bus::step() const
{
    switch (direction) {
    case Direction::Up:
        return {-1, 0};
    case Direction::Right:
        return {0, 1};
    case Direction::Down:
        return {1, 0};
    case Direction::Left:
        return {0, -1};
    }
    return {0, 0};
}

QVector<Cell> Bus::cells() const
{
    QVector<Cell> result;
    const Cell delta = step();
    result.reserve(length());
    for (int i = 0; i < length(); ++i) {
        result.push_back({row + delta.row * i, col + delta.col * i});
    }
    return result;
}

bool Bus::isActive() const
{
    return status != BusStatus::Removed;
}
