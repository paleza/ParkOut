#pragma once

#include <vector>

#include "Position.h"
#include "Direction.h"
#include "BusColor.h"

class Bus {
private:
    int id;

    Position position;

    Direction direction;

    BusColor color;

    int capacity;

    int size;

    bool departed;

    int passengersOnBoard;

public:
    Bus(
        int id,
        Position position,
        Direction direction,
        BusColor color,
        int capacity,
        int size,
        bool departed = false,
        int passengersOnBoard = 0
    );

    int getId() const;

    Position getPosition() const;

    Direction getDirection() const;

    BusColor getColor() const;

    int getCapacity() const;

    int getSize() const;

    bool isDeparted() const;

    int getPassengersOnBoard() const;

    Bus withPosition(Position newPosition) const;

    Bus withDeparted(bool newDeparted) const;

    Bus withPassengersOnBoard(int passengers) const;

    std::vector<Position> occupiedCells() const;
};