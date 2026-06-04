#include "Level.h"
#include "GameState.h"

Level::Level(
    const LevelInfo& info,
    const Board& board,
    const std::vector<Bus>& buses,
    const std::vector<Platform>& platforms,
    const PassengerQueue& passengerQueue
)
    : info(info),
      board(board),
      buses(buses),
      platforms(platforms),
      passengerQueue(passengerQueue)
{
}

const LevelInfo&
Level::getInfo() const
{
    return info;
}

const Board&
Level::getBoard() const
{
    return board;
}

const std::vector<Bus>&
Level::getBuses() const
{
    return buses;
}

const std::vector<Platform>&
Level::getPlatforms() const
{
    return platforms;
}

const PassengerQueue&
Level::getPassengerQueue() const
{
    return passengerQueue;
}

GameState
Level::createInitialState() const
{
    return GameState(
        board,
        buses,
        platforms,
        passengerQueue
    );
}