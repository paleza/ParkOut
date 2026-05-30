#include "Bus.h"

Bus::Bus(
    int id,
    Position position,
    Direction direction,
    BusColor color,
    int capacity,
    int size,
    bool departed,
    int passengersOnBoard
)
    : id(id),
      position(position),
      direction(direction),
      color(color),
      capacity(capacity),
      size(size),
      departed(departed),
      passengersOnBoard(passengersOnBoard) {
}

int Bus::getId() const {
    return id;
}

Position Bus::getPosition() const {
    return position;
}

Direction Bus::getDirection() const {
    return direction;
}

BusColor Bus::getColor() const {
    return color;
}

int Bus::getCapacity() const {
    return capacity;
}

int Bus::getSize() const {
    return size;
}

bool Bus::isDeparted() const {
    return departed;
}

int Bus::getPassengersOnBoard() const {
    return passengersOnBoard;
}

Bus Bus::withPosition(Position newPosition) const {
    return Bus(
        id,
        newPosition,
        direction,
        color,
        capacity,
        size,
        departed,
        passengersOnBoard
    );
}

Bus Bus::withDeparted(bool newDeparted) const {
    return Bus(
        id,
        position,
        direction,
        color,
        capacity,
        size,
        newDeparted,
        passengersOnBoard
    );
}

Bus Bus::withPassengersOnBoard(int passengers) const {
    return Bus(
        id,
        position,
        direction,
        color,
        capacity,
        size,
        departed,
        passengers
    );
}

std::vector<Position> Bus::occupiedCells() const {

    std::vector<Position> cells;

    for (int i = 0; i < size; i++) {

        Position current = position;

        switch (direction) {

            case Direction::Right:
                current.col += i;
                break;

            case Direction::Left:
                current.col -= i;
                break;

            case Direction::Down:
                current.row += i;
                break;

            case Direction::Up:
                current.row -= i;
                break;
        }

        cells.push_back(current);
    }

    return cells;
}