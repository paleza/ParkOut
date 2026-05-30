#pragma once

#include "Position.h"

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

Position directionDelta(Direction);
