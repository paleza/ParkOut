#include "Platform.h"

Platform::Platform(
    int id,
    Position position,
    Direction facing,
    bool occupied
)
    : id(id),
      position(position),
      facing(facing),
      occupied(occupied) {
}

int Platform::getId() const {
    return id;
}

Position Platform::getPosition() const {
    return position;
}

Direction Platform::getFacing() const {
    return facing;
}

bool Platform::isOccupied() const {
    return occupied;
}

const std::vector<Passenger>& Platform::getWaitingPassengers() const {
    return waitingPassengers;
}

void Platform::addPassenger(const Passenger& passenger) {
    waitingPassengers.push_back(passenger);
}

std::vector<Passenger> Platform::getPassengersOfColor(BusColor color) const {

    std::vector<Passenger> result;

    for (const Passenger& passenger : waitingPassengers) {

        if (passenger.getColor() == color) {
            result.push_back(passenger);
        }
    }

    return result;
}

Platform Platform::withOccupied(bool occupied) const {

    Platform copy = *this;

    copy.occupied = occupied;

    return copy;
}