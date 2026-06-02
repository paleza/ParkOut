#include <cassert>

#include "../logic/MoveValidator.h"

void runMoveValidatorTests()
{
    Board board(
        8,
        8
    );

    Bus bus(
        1,
        {2,2},
        Direction::Right,
        BusColor::Red,
        4,
        2
    );

    Platform platform(
        1,
        {2,6},
        Direction::Left
    );

    platform.addPassenger(
        Passenger(
            1,
            BusColor::Red
        )
    );

    std::vector<Bus> buses{
        bus
    };

    std::vector<Platform> platforms{
        platform
    };

    GameState state(
        board,
        buses,
        platforms
    );

    auto result =
        MoveValidator
            ::getValidMoveDestination(
                state,
                1
            );

    assert(
        result.has_value()
    );
}