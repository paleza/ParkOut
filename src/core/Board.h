#pragma once

#include <vector>

#include "Bus.h"
#include "Platform.h"

class Board {
private:
    int rows;
    int cols;

    std::vector<Bus> buses;
    std::vector<Platform> platforms;

public:
    Board(int rows, int cols);

    int getRows() const;

    int getCols() const;

    void addBus(const Bus& bus);

    void addPlatform(const Platform& platform);

    const std::vector<Bus>& getBuses() const;

    const std::vector<Platform>& getPlatforms() const;
};