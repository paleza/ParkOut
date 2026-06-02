#pragma once

#include <string>

namespace ScoreCalculator {

    constexpr int BASE_SCORE = 1000;

    constexpr int MOVE_PENALTY = 10;

    constexpr int TIME_PENALTY = 1;

    constexpr int UNDO_PENALTY = 20;

    constexpr int MIN_MOVES_BONUS = 200;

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