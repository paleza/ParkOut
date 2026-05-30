#pragma once

#include "Position.h"
#include "Direction.h"
#include "BusColor.h"

class Bus {
private:
    Position position;
    Direction direction;
    BusColor color;

    int capacity;
    int size;

public:
    Bus(Position position,
        Direction direction,
        BusColor color,
        int capacity,
        int size);

    Position getPosition() const;

    Direction getDirection() const;

    BusColor getColor() const;

    int getCapacity() const;

    int getSize() const;
};