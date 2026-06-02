#pragma once

#include <optional>

#include "../engine/GameState.h"
#include "../engine/Level.h"

class GameController {
private:
    GameState currentState;

public:
    explicit GameController(
        const Level& level
    );

    const GameState& getState() const;

    bool moveBus(
        int busId
    );

    bool undo();

    bool isVictory() const;
};