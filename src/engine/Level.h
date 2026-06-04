#pragma once

#include <string>
#include <vector>

#include "Board.h"
#include "Bus.h"
#include "Platform.h"
#include "PassengerQueue.h"

class GameState;

struct LevelInfo
{
    int id;

    std::string name;

    std::string difficulty;

    int minMoves;
};

class Level
{
private:

    LevelInfo info;

    Board board;

    std::vector<Bus> buses;

    std::vector<Platform> platforms;

    PassengerQueue passengerQueue;

public:

    Level(
        const LevelInfo& info,
        const Board& board,
        const std::vector<Bus>& buses,
        const std::vector<Platform>& platforms,
        const PassengerQueue& passengerQueue = PassengerQueue()
    );

    const LevelInfo& getInfo() const;

    const Board& getBoard() const;

    const std::vector<Bus>& getBuses() const;

    const std::vector<Platform>& getPlatforms() const;

    const PassengerQueue&
    getPassengerQueue() const;

    GameState createInitialState() const;
};