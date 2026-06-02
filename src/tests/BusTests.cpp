#include <cassert>

#include "../src/engine/Bus.h"

void runBusTests()
{
    {
        Bus bus(
            1,
            Position{2,1},
            Direction::Right,
            BusColor::Red,
            4,
            2
        );

        auto cells =
            bus.occupiedCells();

        assert(cells.size() == 2);

        assert(cells[0].row == 2);
        assert(cells[0].col == 1);

        assert(cells[1].row == 2);
        assert(cells[1].col == 2);
    }

    {
        Bus bus(
            1,
            Position{2,1},
            Direction::Left,
            BusColor::Red,
            4,
            3
        );

        auto cells =
            bus.occupiedCells();

        assert(cells.size() == 3);

        assert(cells[0].row == 2);
        assert(cells[0].col == 1);

        assert(cells[1].row == 2);
        assert(cells[1].col == 0);

        assert(cells[2].row == 2);
        assert(cells[2].col == -1);
    }

    {
        Bus bus(
            1,
            Position{1,3},
            Direction::Down,
            BusColor::Blue,
            4,
            3
        );

        auto cells =
            bus.occupiedCells();

        assert(cells.size() == 3);

        assert(cells[0].row == 1);
        assert(cells[0].col == 3);

        assert(cells[1].row == 2);
        assert(cells[1].col == 3);

        assert(cells[2].row == 3);
        assert(cells[2].col == 3);
    }

    {
        Bus bus(
            1,
            Position{4,2},
            Direction::Up,
            BusColor::Green,
            4,
            2
        );

        auto cells =
            bus.occupiedCells();

        assert(cells[0].row == 4);
        assert(cells[0].col == 2);

        assert(cells[1].row == 3);
        assert(cells[1].col == 2);
    }
}