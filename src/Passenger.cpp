#include "Passenger.h"

#include <utility>

Passenger::Passenger(QString idValue, QColor colorValue)
    : id(std::move(idValue))
    , color(colorValue)
{
}
