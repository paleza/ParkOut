#include "Direction.h"

Position directionDelta(Direction direction)
{
    switch(direction)
    {
        case Direction::Up:
            return {-1, 0};

        case Direction::Down:
            return {1, 0};

        case Direction::Left:
            return {0, -1};

        case Direction::Right:
            return {0, 1};
    }

    return {0, 0};
}