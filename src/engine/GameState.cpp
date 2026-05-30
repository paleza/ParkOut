#include "GameState.h"

GameState::GameState(
    int rows,
    int cols,
    const std::vector<Bus>& buses,
    const std::vector<Platform>& platforms,
    int moveCount,
    int undoCount
)
    : rows(rows),
      cols(cols),
      buses(buses),
      platforms(platforms),
      moveCount(moveCount),
      undoCount(undoCount) {
}

int GameState::getRows() const {
    return rows;
}

int GameState::getCols() const {
    return cols;
}

int GameState::getMoveCount() const {
    return moveCount;
}

int GameState::getUndoCount() const {
    return undoCount;
}

const std::vector<Bus>& GameState::getBuses() const {
    return buses;
}

const std::vector<Platform>& GameState::getPlatforms() const {
    return platforms;
}

const std::vector<Move>& GameState::getMoveHistory() const {
    return moveHistory;
}

bool GameState::isCellOccupied(Position position) const {
    for (const Bus& bus : buses) {

        if (bus.getPosition().row == position.row &&
            bus.getPosition().col == position.col) {

            return true;
            }
    }

    return false;
}

bool GameState::isVictory() const {

    return buses.empty();
}