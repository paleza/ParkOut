#pragma once

#include "../engine/GameState.h"

namespace DifficultyAnalyzer {

    int countBlockedBuses(
        const GameState& state
    );

    int estimateMinimumMoves(
        const GameState& state
    );

    int computeDifficultyScore(
        const GameState& state
    );
}