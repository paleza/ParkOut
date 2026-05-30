#pragma once

#include "Position.h"

class Platform {
private:
    Position position;
    bool occupied;

public:
    Platform(Position position);

    Position getPosition() const;

    bool isOccupied() const;

    void setOccupied(bool occupied);
};