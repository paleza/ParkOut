#pragma once

#include <QColor>
#include <QString>
#include <QVector>

enum class Direction {
    Up,
    Right,
    Down,
    Left
};

enum class BusStatus {
    Parked,
    Driving,
    Boarding,
    Removed
};

struct Cell {
    int row = 0;
    int col = 0;
};

class Bus {
public:
    Bus() = default;
    Bus(QString id, int row, int col, int capacity, Direction direction, QColor color);

    QString id;
    int row = 0;
    int col = 0;
    int capacity = 4;
    int occupied = 0;
    Direction direction = Direction::Right;
    QColor color;
    BusStatus status = BusStatus::Parked;

    int length() const;
    Cell step() const;
    QVector<Cell> cells() const;
    bool isActive() const;
};
