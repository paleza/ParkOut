#include <cassert>

#include "../src/engine/Platform.h"

void runPlatformTests()
{
    Platform platform(
        1,
        {2,2},
        Direction::Left
    );

    platform.addPassenger(
        Passenger(
            1,
            BusColor::Red
        )
    );

    platform.addPassenger(
        Passenger(
            2,
            BusColor::Red
        )
    );

    platform.addPassenger(
        Passenger(
            3,
            BusColor::Blue
        )
    );

    assert(
        platform.countPassengers()
        == 3
    );

    assert(
        platform.countPassengersOfColor(
            BusColor::Red
        ) == 2
    );

    int removed =
        platform.removePassengersOfColor(
            BusColor::Red,
            1
        );

    assert(
        removed == 1
    );

    assert(
        platform.countPassengers()
        == 2
    );

    assert(
        platform.countPassengersOfColor(
            BusColor::Red
        ) == 1
    );

    assert(
        platform.countPassengersOfColor(
            BusColor::Blue
        ) == 1
    );
}