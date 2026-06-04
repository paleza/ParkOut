#pragma once

#include <optional>
#include <vector>

#include "../engine/GameState.h"

namespace MoveValidator
{
    bool isPlatformCompatible(
        const Platform& platform
    );

    std::optional<Position>
    getValidMoveDestination(
        const GameState& state,
        int busId
    );

    std::vector<int>
    getMovableBuses(
        const GameState& state
    );

    bool isDeadlock(
        const GameState& state
    );
}