#pragma once

#include <vector>

#include "Position.h"
#include "Direction.h"
#include "Passenger.h"
#include "BusColor.h"

class Platform {
private:
    int id;

    Position position;

    Direction facing;

    bool occupied;

    std::vector<Passenger> waitingPassengers;

public:
    Platform(
        int id,
        Position position,
        Direction facing,
        bool occupied = false
    );

    int getId() const;

    Position getPosition() const;

    Direction getFacing() const;

    bool isOccupied() const;

    const std::vector<Passenger>& getWaitingPassengers() const;

    void addPassenger(
        const Passenger& passenger
    );

    std::vector<Passenger> getPassengersOfColor(
        BusColor color
    ) const;

    int countPassengersOfColor(
        BusColor color
    ) const;

    int countPassengers() const;

    bool hasPassengers() const;

    int removePassengersOfColor(
        BusColor color,
        int amount
    );

    Platform withOccupied(
        bool occupied
    ) const;
};