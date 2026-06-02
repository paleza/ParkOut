#include "GameState.h"

GameState::GameState(
    const Board& board,
    const std::vector<Bus>& buses,
    const std::vector<Platform>& platforms,
    int moveCount,
    int undoCount,
    const std::vector<Move>& moveHistory
)
    : board(board),
      buses(buses),
      platforms(platforms),
      moveHistory(moveHistory),
      moveCount(moveCount),
      undoCount(undoCount)
{
}

const Board& GameState::getBoard() const
{
    return board;
}

const std::vector<Bus>& GameState::getBuses() const
{
    return buses;
}

const std::vector<Platform>& GameState::getPlatforms() const
{
    return platforms;
}

const std::vector<Move>& GameState::getMoveHistory() const
{
    return moveHistory;
}

int GameState::getMoveCount() const
{
    return moveCount;
}

int GameState::getUndoCount() const
{
    return undoCount;
}

bool GameState::isCellOccupied(
    Position position
) const
{
    for (const Bus& bus : buses)
    {
        if (bus.isDeparted())
        {
            continue;
        }

        for (const Position& cell :
             bus.occupiedCells())
        {
            if (cell == position)
            {
                return true;
            }
        }
    }

    return false;
}

bool GameState::isVictory() const
{
    for (const Bus& bus : buses)
    {
        if (!bus.isDeparted())
        {
            return false;
        }
    }

    return true;
}

std::optional<Bus>
GameState::findBusById(
    int busId
) const
{
    for (const Bus& bus : buses)
    {
        if (bus.getId() == busId)
        {
            return bus;
        }
    }

    return std::nullopt;
}

std::optional<Platform>
GameState::findPlatformById(
    int platformId
) const
{
    for (const Platform& platform :
         platforms)
    {
        if (platform.getId() == platformId)
        {
            return platform;
        }
    }

    return std::nullopt;
}

GameState GameState::applyMove(
    const Move& move
) const
{
    std::vector<Bus> updatedBuses =
        buses;

    for (Bus& bus : updatedBuses)
    {
        if (bus.getId() == move.getBusId())
        {
            bus =
                bus.withDeparted(true);

            break;
        }
    }

    std::vector<Move> updatedHistory =
        moveHistory;

    updatedHistory.push_back(
        move
    );

    return GameState(
        board,
        updatedBuses,
        platforms,
        moveCount + 1,
        undoCount,
        updatedHistory
    );
}

GameState GameState::applyUndo() const
{
    if (moveHistory.empty())
    {
        return *this;
    }

    Move lastMove =
        moveHistory.back();

    std::vector<Bus> updatedBuses =
        buses;

    for (Bus& bus : updatedBuses)
    {
        if (bus.getId() ==
            lastMove.getBusId())
        {
            bus =
                bus.withDeparted(false)
                   .withPosition(
                        lastMove.getFromPosition()
                   );

            break;
        }
    }

    std::vector<Move> updatedHistory =
        moveHistory;

    updatedHistory.pop_back();

    return GameState(
        board,
        updatedBuses,
        platforms,
        moveCount > 0
            ? moveCount - 1
            : 0,
        undoCount + 1,
        updatedHistory
    );
}