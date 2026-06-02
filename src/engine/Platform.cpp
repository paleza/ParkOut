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
      occupied(occupied)
{
}

int Platform::getId() const
{
    return id;
}

Position Platform::getPosition() const
{
    return position;
}

Direction Platform::getFacing() const
{
    return facing;
}

bool Platform::isOccupied() const
{
    return occupied;
}

const std::vector<Passenger>&
Platform::getWaitingPassengers() const
{
    return waitingPassengers;
}

void Platform::addPassenger(
    const Passenger& passenger
)
{
    waitingPassengers.push_back(
        passenger
    );
}

std::vector<Passenger>
Platform::getPassengersOfColor(
    BusColor color
) const
{
    std::vector<Passenger> result;

    for (const Passenger& passenger :
         waitingPassengers)
    {
        if (passenger.getColor() == color)
        {
            result.push_back(
                passenger
            );
        }
    }

    return result;
}

int Platform::countPassengersOfColor(
    BusColor color
) const
{
    int count = 0;

    for (const Passenger& passenger :
         waitingPassengers)
    {
        if (passenger.getColor() == color)
        {
            count++;
        }
    }

    return count;
}

int Platform::countPassengers() const
{
    return static_cast<int>(
        waitingPassengers.size()
    );
}

bool Platform::hasPassengers() const
{
    return !waitingPassengers.empty();
}

int Platform::removePassengersOfColor(
    BusColor color,
    int amount
)
{
    int removed = 0;

    auto it = waitingPassengers.begin();

    while (
        it != waitingPassengers.end() &&
        removed < amount
    )
    {
        if (it->getColor() == color)
        {
            it =
                waitingPassengers.erase(
                    it
                );

            removed++;
        }
        else
        {
            ++it;
        }
    }

    return removed;
}

Platform Platform::withOccupied(
    bool occupied
) const
{
    Platform copy = *this;

    copy.occupied = occupied;

    return copy;
}