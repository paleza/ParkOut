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

bool Board::isInside(Position position) const {

    return position.row >= 0 &&
           position.row < rows &&
           position.col >= 0 &&
           position.col < cols;
}