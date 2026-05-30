#include "Passenger.h"

Passenger::Passenger(int id,
                     BusColor color)
    : id(id),
      color(color) {
}

int Passenger::getId() const {
    return id;
}

BusColor Passenger::getColor() const {
    return color;
}