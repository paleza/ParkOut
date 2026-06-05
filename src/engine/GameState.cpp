#include "GameState.h"

GameState::GameState(
    const Board& board,
    const std::vector<Bus>& buses,
    const std::vector<Platform>& platforms,
    const PassengerQueue& passengerQueue,
    int moveCount,
    int undoCount,
    const std::vector<Move>& moveHistory,
    const std::vector<GameState>& undoHistory
)
    : board(board),
      buses(buses),
      platforms(platforms),
      passengerQueue(passengerQueue),
      moveHistory(moveHistory),
      undoHistory(undoHistory),
      moveCount(moveCount),
      undoCount(undoCount)
{
}

const Board&
GameState::getBoard() const
{
    return board;
}

const std::vector<Bus>&
GameState::getBuses() const
{
    return buses;
}

const std::vector<Platform>&
GameState::getPlatforms() const
{
    return platforms;
}

const PassengerQueue&
GameState::getPassengerQueue() const
{
    return passengerQueue;
}

const std::vector<Move>&
GameState::getMoveHistory() const
{
    return moveHistory;
}

const std::vector<GameState>&
GameState::getUndoHistory() const
{
    return undoHistory;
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

bool GameState::isBusAtPlatform(
    int busId
) const
{
    return isBusOnPlatform(
        busId
    );
}

bool GameState::isBusOnPlatform(
    int busId
) const
{
    for (const Platform& platform :
         platforms)
    {
        if (
            platform.getOccupyingBusId()
            == busId
        )
        {
            return true;
        }
    }

    return false;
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
        if (
            platform.getId()
            == platformId
        )
        {
            return platform;
        }
    }

    return std::nullopt;
}

GameState GameState::processBoarding() const
{
    std::vector<Bus> updatedBuses =
        buses;

    std::vector<Platform> updatedPlatforms =
        platforms;

    PassengerQueue updatedQueue =
        passengerQueue;

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (Bus& bus : updatedBuses)
        {
            if (
                updatedQueue.hasPassengers()
                &&
                updatedQueue.getPassengers().front().getColor()
                    != bus.getColor()
                )
            {
                continue;
            }

            if (bus.isDeparted())
            {
                continue;
            }

            bool parked = false;

            for (const Platform& platform :
                 updatedPlatforms)
            {
                if (
                    platform.getOccupyingBusId()
                    == bus.getId()
                    )
                {
                    parked = true;
                    break;
                }
            }

            if (!parked)
            {
                continue;
            }

            int boarded =
                updatedQueue
                    .boardPassengersForBus(
                        bus.getColor(),
                        bus.freeSeats()
                        );

            if (boarded > 0)
            {
                bus =
                    bus.withPassengersOnBoard(
                        bus.getPassengersOnBoard()
                        + boarded
                        );

                changed = true;
            }
        }
    }

    for (Bus& bus : updatedBuses)
    {
        if (
            bus.getPassengersOnBoard()
            >= bus.getCapacity()
        )
        {
            bus =
                bus.withDeparted(
                    true
                );

            for (Platform& platform :
                 updatedPlatforms)
            {
                if (
                    platform.getOccupyingBusId()
                    == bus.getId()
                )
                {
                    platform =
                        platform.withOccupyingBus(
                            -1
                        );
                }
            }
        }
    }

    return GameState(
        board,
        updatedBuses,
        updatedPlatforms,
        updatedQueue,
        moveCount,
        undoCount,
        moveHistory,
        undoHistory
    );
}

GameState GameState::applyMove(
    const Move& move
) const
{
    std::vector<GameState> newUndoHistory =
        undoHistory;

    newUndoHistory.push_back(
        *this
    );

    std::vector<Bus> updatedBuses =
        buses;

    std::vector<Platform> updatedPlatforms =
        platforms;

    for (Bus& bus : updatedBuses)
    {
        if (
            bus.getId()
            == move.getBusId()
        )
        {
            bus =
                bus.withPosition(
                    move.getToPosition()
                );
        }
    }

    for (Platform& platform :
         updatedPlatforms)
    {
        if (
            platform.getPosition()
            ==
            move.getToPosition()
        )
        {
            platform =
                platform.withOccupyingBus(
                    move.getBusId()
                );
        }
    }

    std::vector<Move> history =
        moveHistory;

    history.push_back(
        move
    );

    GameState next(
        board,
        updatedBuses,
        updatedPlatforms,
        passengerQueue,
        moveCount + 1,
        undoCount,
        history,
        newUndoHistory
    );

    return next.processBoarding();
}

GameState GameState::applyUndo() const
{
    if (
        undoHistory.empty()
    )
    {
        return *this;
    }

    GameState previous =
        undoHistory.back();

    previous.undoCount =
        undoCount + 1;

    return previous;
}