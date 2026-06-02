#include <cassert>

#include "../src/logic/ScoreCalculator.h"

void runScoreCalculatorTests()
{
    int score =
        ScoreCalculator::calculateScore(
            20,
            20,
            0,
            0
        );

    assert(score > 0);

    assert(
        ScoreCalculator::getRating(
            1200
        ) == "S"
    );

    assert(
        ScoreCalculator::getRating(
            1000
        ) == "A"
    );

    assert(
        ScoreCalculator::getRating(
            700
        ) == "B"
    );

    assert(
        ScoreCalculator::getRating(
            500
        ) == "C"
    );

    assert(
        ScoreCalculator::getRating(
            300
        ) == "D"
    );
}