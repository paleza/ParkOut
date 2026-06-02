#pragma once

#include <optional>
#include <vector>

#include "Board.h"
#include "Bus.h"
#include "Move.h"
#include "Platform.h"

class GameState {
private:
    Board board;

    std::vector<Bus> buses;

    std::vector<Platform> platforms;

    std::vector<Move> moveHistory;

    int moveCount;

    int undoCount;

public:
    GameState(
        const Board& board,
        const std::vector<Bus>& buses,
        const std::vector<Platform>& platforms,
        int moveCount = 0,
        int undoCount = 0,
        const std::vector<Move>& moveHistory = {}
    );

    const Board& getBoard() const;

    const std::vector<Bus>& getBuses() const;

    const std::vector<Platform>& getPlatforms() const;

    const std::vector<Move>& getMoveHistory() const;

    int getMoveCount() const;

    int getUndoCount() const;

    bool isCellOccupied(Position position) const;

    bool isVictory() const;

    std::optional<Bus> findBusById(int busId) const;

    std::optional<Platform> findPlatformById(int platformId) const;

    GameState applyMove(
        const Move& move
    ) const;

    GameState applyUndo() const;
};