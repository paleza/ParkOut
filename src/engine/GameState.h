#pragma once

#include <optional>
#include <vector>

#include "Board.h"
#include "Bus.h"
#include "Move.h"
#include "Platform.h"
#include "PassengerQueue.h"

class GameState
{
private:

    Board board;

    std::vector<Bus> buses;

    std::vector<Platform> platforms;

    PassengerQueue passengerQueue;

    std::vector<Move> moveHistory;

    std::vector<GameState> undoHistory;

    int moveCount;

    int undoCount;

public:

    GameState(
        const Board& board,
        const std::vector<Bus>& buses,
        const std::vector<Platform>& platforms,
        const PassengerQueue& passengerQueue = PassengerQueue(),
        int moveCount = 0,
        int undoCount = 0,
        const std::vector<Move>& moveHistory = {},
        const std::vector<GameState>& undoHistory = {}
    );

    const Board& getBoard() const;

    const std::vector<Bus>& getBuses() const;

    const std::vector<Platform>& getPlatforms() const;

    const PassengerQueue&
    getPassengerQueue() const;

    const std::vector<Move>&
    getMoveHistory() const;

    const std::vector<GameState>&
    getUndoHistory() const;

    int getMoveCount() const;

    int getUndoCount() const;

    bool isCellOccupied(
        Position position
    ) const;

    bool isVictory() const;

    bool isBusAtPlatform(
        int busId
    ) const;

    bool isBusOnPlatform(
        int busId
    ) const;

    std::optional<Bus>
    findBusById(
        int busId
    ) const;

    std::optional<Platform>
    findPlatformById(
        int platformId
    ) const;

    GameState processBoarding() const;

    GameState applyMove(
        const Move& move
    ) const;

    GameState applyUndo() const;
};