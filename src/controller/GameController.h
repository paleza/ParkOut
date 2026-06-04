#pragma once

#include "../engine/GameState.h"
#include "../engine/Level.h"

class GameController
{
private:

    Level level;

    GameState currentState;

public:

    explicit GameController(
        const Level& level
    );

    const GameState&
    getState() const;

    bool moveBus(
        int busId
    );

    bool undo();

    void restart();

    bool isVictory() const;
};