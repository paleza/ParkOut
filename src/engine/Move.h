#pragma once

#include "Position.h"

class Move {
private:
    int busId;

    Position fromPosition;
    Position toPosition;

    int platformId;

public:
    Move(
        int busId,
        Position fromPosition,
        Position toPosition,
        int platformId
    );

    int getBusId() const;

    Position getFromPosition() const;

    Position getToPosition() const;

    int getPlatformId() const;

    bool reachesPlatform() const;
};