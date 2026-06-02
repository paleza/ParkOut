#include "ScoreCalculator.h"

#include <algorithm>

int ScoreCalculator::calculateScore(
    int moves,
    int minimumMoves,
    int elapsedSeconds,
    int undoCount
)
{
    int score =
        BASE_SCORE
        - (moves * MOVE_PENALTY)
        - (elapsedSeconds * TIME_PENALTY)
        - (undoCount * UNDO_PENALTY);

    if (moves == minimumMoves)
    {
        score += MIN_MOVES_BONUS;
    }

    return std::max(
        0,
        score
    );
}

std::string ScoreCalculator::getRating(
    int score
)
{
    if (score >= 1100)
    {
        return "S";
    }

    if (score >= 900)
    {
        return "A";
    }

    if (score >= 700)
    {
        return "B";
    }

    if (score >= 500)
    {
        return "C";
    }

    return "D";
}