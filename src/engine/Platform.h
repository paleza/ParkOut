#pragma once

#include "Position.h"
#include "Direction.h"

class Platform
{
private:

    int id;

    Position position;

    Direction facing;

    bool occupied;

    int occupyingBusId;

public:

    Platform(
        int id,
        Position position,
        Direction facing,
        bool occupied = false,
        int occupyingBusId = -1
    );

    int getId() const;

    Position getPosition() const;

    Direction getFacing() const;

    bool isOccupied() const;

    int getOccupyingBusId() const;

    Platform withOccupied(
        bool occupied
    ) const;

    Platform withOccupyingBus(
        int busId
    ) const;
};