#include "DifficultyAnalyzer.h"
#include "MoveValidator.h"

int DifficultyAnalyzer::countBlockedBuses(
    const GameState& state
)
{
    auto movable =
        MoveValidator::getMovableBuses(state);

    int blocked = 0;

    for (const Bus& bus : state.getBuses())
    {
        bool found = false;

        for (int id : movable)
        {
            if (id == bus.getId())
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            blocked++;
        }
    }

    return blocked;
}

int DifficultyAnalyzer::estimateMinimumMoves(
    const GameState& state
)
{
    return static_cast<int>(
        state.getBuses().size()
    );
}

int DifficultyAnalyzer::computeDifficultyScore(
    const GameState& state
)
{
    int blocked =
        countBlockedBuses(state);

    int buses =
        static_cast<int>(
            state.getBuses().size()
        );

    int score =
        buses * 10 +
        blocked * 15;

    return score;
}