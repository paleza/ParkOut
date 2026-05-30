#pragma once

struct Position {
    int row;
    int col;

    bool operator==(const Position&) const;
    bool operator!=(const Position&) const;
    Position operator+(const Position&) const;
};
