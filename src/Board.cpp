#include "Board.h"

Board::Board(int rows, int cols)
    : m_rows(rows)
    , m_cols(cols)
{
}

int Board::rows() const
{
    return m_rows;
}

int Board::cols() const
{
    return m_cols;
}

bool Board::contains(int row, int col) const
{
    return row >= 0 && row < m_rows && col >= 0 && col < m_cols;
}

int Board::toIndex(int row, int col) const
{
    return row * m_cols + col;
}
