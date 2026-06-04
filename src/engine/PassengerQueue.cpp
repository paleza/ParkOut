#include "PassengerQueue.h"

const std::vector<Passenger>&
PassengerQueue::getPassengers() const
{
    return passengers;
}

void PassengerQueue::addPassenger(
    const Passenger& passenger
)
{
    passengers.push_back(
        passenger
    );
}

int PassengerQueue::countPassengers() const
{
    return static_cast<int>(
        passengers.size()
    );
}

int PassengerQueue::countPassengersOfColor(
    BusColor color
) const
{
    int count = 0;

    for (const Passenger& passenger :
         passengers)
    {
        if (
            passenger.getColor()
            == color
        )
        {
            count++;
        }
    }

    return count;
}

bool PassengerQueue::hasPassengers() const
{
    return !passengers.empty();
}

bool PassengerQueue::hasPassengersOfColor(
    BusColor color
) const
{
    return countPassengersOfColor(
        color
    ) > 0;
}

int PassengerQueue::removePassengersOfColor(
    BusColor color,
    int amount
)
{
    int removed = 0;

    auto it =
        passengers.begin();

    while (
        it != passengers.end()
        &&
        removed < amount
    )
    {
        if (
            it->getColor()
            == color
        )
        {
            it =
                passengers.erase(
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

int PassengerQueue::boardPassengersForBus(
    BusColor color,
    int freeSeats
)
{
    int boarded = 0;

    while (
        !passengers.empty()
        &&
        boarded < freeSeats
    )
    {
        if (
            passengers.front()
                .getColor()
            != color
        )
        {
            break;
        }

        passengers.erase(
            passengers.begin()
        );

        boarded++;
    }

    return boarded;
}