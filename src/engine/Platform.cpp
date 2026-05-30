#include "Platform.h"

Platform::Platform(Position position)
    : position(position),
      occupied(false) {
}

Position Platform::getPosition() const {
    return position;
}

bool Platform::isOccupied() const {
    return occupied;
}

void Platform::setOccupied(bool occupied) {
    this->occupied = occupied;
}