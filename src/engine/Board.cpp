#include "Board.h"

Board::Board(int rows, int cols)
    : rows(rows),
      cols(cols) {
}

int Board::getRows() const {
    return rows;
}

int Board::getCols() const {
    return cols;
}

void Board::addBus(const Bus& bus) {
    buses.push_back(bus);
}

void Board::addPlatform(const Platform& platform) {
    platforms.push_back(platform);
}

const std::vector<Bus>& Board::getBuses() const {
    return buses;
}

const std::vector<Platform>& Board::getPlatforms() const {
    return platforms;
}