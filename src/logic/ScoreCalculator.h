#pragma once

#include <string>

namespace ScoreCalculator {

    int calculateScore(
        int moves,
        int minimumMoves,
        int elapsedSeconds,
        int undoCount
    );

    std::string getRating(
        int score
    );
}