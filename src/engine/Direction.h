#pragma once

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

Position directionDelta(Direction);
