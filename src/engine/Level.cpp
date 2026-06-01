#include "Level.h"
#include "GameState.h"

Level::Level(
    const LevelInfo& info,
    const Board& board,
    const std::vector<Bus>& buses,
    const std::vector<Platform>& platforms
)
    : info(info),
      board(board),
      buses(buses),
      platforms(platforms) {
}

const LevelInfo& Level::getInfo() const {
    return info;
}

const Board& Level::getBoard() const {
    return board;
}

const std::vector<Bus>& Level::getBuses() const {
    return buses;
}

const std::vector<Platform>& Level::getPlatforms() const {
    return platforms;
}

GameState Level::createInitialState() const {

    return GameState(
        board,
        buses,
        platforms
    );
}