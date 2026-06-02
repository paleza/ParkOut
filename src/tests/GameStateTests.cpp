#include <cassert>

#include "../engine/GameState.h"

void runGameStateTests()
{
    Board board(
        8,
        8
    );

    std::vector<Bus> buses;

    std::vector<Platform> platforms;

    GameState state(
        board,
        buses,
        platforms
    );

    assert(
        state.getBoard()
            .getRows() == 8
    );

    assert(
        state.isVictory()
    );
}