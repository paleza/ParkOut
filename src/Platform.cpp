#include "Platform.h"

#include <utility>

Platform::Platform(QString idValue, int rowValue, int colValue, QColor colorValue)
    : id(std::move(idValue))
    , row(rowValue)
    , col(colValue)
    , color(colorValue)
{
}

bool Platform::isFree() const
{
    return occupiedBy.isEmpty();
}
