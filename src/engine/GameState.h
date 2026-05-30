#pragma once

#include <vector>

#include "Bus.h"
#include "Platform.h"
#include "Move.h"

class GameState {
private:
    int rows;
    int cols;

    std::vector<Bus> buses;
    std::vector<Platform> platforms;

    int moveCount;
    int undoCount;

    std::vector<Move> moveHistory;

public:
    GameState(
        int rows,
        int cols,
        const std::vector<Bus>& buses,
        const std::vector<Platform>& platforms,
        int moveCount = 0,
        int undoCount = 0
    );

    int getRows() const;

    int getCols() const;

    int getMoveCount() const;

    int getUndoCount() const;

    const std::vector<Bus>& getBuses() const;

    const std::vector<Platform>& getPlatforms() const;

    const std::vector<Move>& getMoveHistory() const;

    bool isCellOccupied(Position position) const;

    bool isVictory() const;
};