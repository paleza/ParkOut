#include <iostream>

#include "../logic/ScoreCalculator.h"

int main()
{
    int score =
        ScoreCalculator::calculateScore(
            20,
            20,
            30,
            0
        );

    std::cout << score << '\n';

    std::cout
        << ScoreCalculator::getRating(score)
        << '\n';

    return 0;
}