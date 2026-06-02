#include <cassert>

#include "../src/engine/GameState.h"

void runCollisionTests()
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

    std::vector<Bus> buses{
        redBus
    };

    std::vector<Platform> platforms;

    GameState state(
        board,
        buses,
        platforms
    );

    assert(
        state.isCellOccupied(
            {2,1}
        )
    );

    assert(
        state.isCellOccupied(
            {2,2}
        )
    );

    assert(
        !state.isCellOccupied(
            {2,3}
        )
    );

    assert(
        !state.isCellOccupied(
            {0,0}
        )
    );
}