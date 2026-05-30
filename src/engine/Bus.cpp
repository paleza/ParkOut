#include "Bus.h"

Bus::Bus(Position position,
         Direction direction,
         BusColor color,
         int capacity,
         int size)
    : position(position),
      direction(direction),
      color(color),
      capacity(capacity),
      size(size) {
}

Position Bus::getPosition() const {
    return position;
}

Direction Bus::getDirection() const {
    return direction;
}

BusColor Bus::getColor() const {
    return color;
}

int Bus::getCapacity() const {
    return capacity;
}

int Bus::getSize() const {
    return size;
}

