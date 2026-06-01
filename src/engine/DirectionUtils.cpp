#include "DirectionUtils.h"

std::string directionToString(
    Direction direction
)
{
    switch(direction)
    {
        case Direction::Up:
            return "Up";

        case Direction::Down:
            return "Down";

        case Direction::Left:
            return "Left";

        case Direction::Right:
            return "Right";
    }

    return "Right";
}

Direction stringToDirection(
    const std::string& value
)
{
    if(value == "Up")
        return Direction::Up;

    if(value == "Down")
        return Direction::Down;

    if(value == "Left")
        return Direction::Left;

    return Direction::Right;
}