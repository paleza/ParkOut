#pragma once

#include <string>

enum class BusColor {
    Red,
    Blue,
    Green,
    Yellow
};

std::string busColorToString(
    BusColor color
);

BusColor stringToBusColor(
    const std::string& value
);