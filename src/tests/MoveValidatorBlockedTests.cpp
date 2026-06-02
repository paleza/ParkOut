#include <cassert>

#include "../src/logic/MoveValidator.h"

void runMoveValidatorBlockedTests()
{
    Board board(
        8,
        8
    );

    Bus redBus(
        1,
        {2,1},
        Direction::Right,
        BusColor::Red,
        4,
        2
    );

    Bus blueBus(
        2,
        {2,4},
        Direction::Right,
        BusColor::Blue,
        4,
        2
    );

    Platform redPlatform(
        1,
        {2,7},
        Direction::Left
    );

    redPlatform.addPassenger(
        Passenger(
            1,
            BusColor::Red
        )
    );

    std::vector<Bus> buses{
        redBus,
        blueBus
    };

    std::vector<Platform> platforms{
        redPlatform
    };

    GameState state(
        board,
        buses,
        platforms
    );

    auto destination =
        MoveValidator
            ::getValidMoveDestination(
                state,
                1
            );

    assert(
        !destination.has_value()
    );
}