#pragma once

#include <vector>

#include "Passenger.h"
#include "BusColor.h"

class PassengerQueue
{
private:

    std::vector<Passenger> passengers;

public:

    PassengerQueue() = default;

    const std::vector<Passenger>&
    getPassengers() const;

    void addPassenger(
        const Passenger& passenger
    );

    int countPassengers() const;

    int countPassengersOfColor(
        BusColor color
    ) const;

    bool hasPassengers() const;

    bool hasPassengersOfColor(
        BusColor color
    ) const;

    int removePassengersOfColor(
        BusColor color,
        int amount
    );

    int boardPassengersForBus(
        BusColor color,
        int freeSeats
    );
};