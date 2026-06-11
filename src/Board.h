#pragma once

class Board {
public:
    Board(int rows = 8, int cols = 8);

    int rows() const;
    int cols() const;
    bool contains(int row, int col) const;
    int toIndex(int row, int col) const;

private:
    int m_rows = 8;
    int m_cols = 8;
};
