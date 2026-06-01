#pragma once

#include <string>

#include "Direction.h"

std::string directionToString(
    Direction direction
);

Direction stringToDirection(
    const std::string& value
);