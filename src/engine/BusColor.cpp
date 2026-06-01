#include "BusColor.h"

std::string busColorToString(
    BusColor color
)
{
    switch (color)
    {
        case BusColor::Red:
            return "Red";

        case BusColor::Blue:
            return "Blue";

        case BusColor::Green:
            return "Green";

        case BusColor::Yellow:
            return "Yellow";
    }

    return "Red";
}

BusColor stringToBusColor(
    const std::string& value
)
{
    if (value == "Red")
    {
        return BusColor::Red;
    }

    if (value == "Blue")
    {
        return BusColor::Blue;
    }

    if (value == "Green")
    {
        return BusColor::Green;
    }

    if (value == "Yellow")
    {
        return BusColor::Yellow;
    }

    return BusColor::Red;
}