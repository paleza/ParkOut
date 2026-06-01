#include "ScoreCalculator.h"

#include <algorithm>

int ScoreCalculator::calculateScore(
    int moves,
    int minimumMoves,
    int elapsedSeconds,
    int undoCount
)
{
    const int baseScore = 1000;

    const int movePenalty = 10;

    const int timePenalty = 1;

    const int undoPenalty = 5;

    const int perfectBonus = 100;

    int score =
        baseScore
        - (moves * movePenalty)
        - (elapsedSeconds * timePenalty)
        - (undoCount * undoPenalty);

    if (moves == minimumMoves)
    {
        score += perfectBonus;
    }

    return std::max(0, score);
}

std::string ScoreCalculator::getRating(
    int score
)
{
    if (score >= 950)
    {
        return "S";
    }

    if (score >= 850)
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