#pragma once

#include "Position.h"

class Board {
private:
    int rows;
    int cols;

public:
    Board(int rows, int cols);

    int getRows() const;

    int getCols() const;

    bool isInside(Position position) const;
};