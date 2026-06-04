#include <iostream>
#include <cassert>

#include "../engine/GameState.h"
#include "../logic/MoveValidator.h"

void runGameplayTest05()
{
    std::cout
        << "\n=== GAMEPLAY TEST 05 ===\n";

    Board board(
        8,
        8
    );

    Bus redBus(
        1,
        {2,1},
        Direction::Right,
        BusColor::Red,
        4,
        2
    );

    Bus blueBus(
        2,
        {2,4},
        Direction::Right,
        BusColor::Blue,
        4,
        2
    );

    Platform slot(
        1,
        {2,7},
        Direction::Left
    );

    PassengerQueue queue;

    queue.addPassenger(
        Passenger(
            1,
            BusColor::Red
        )
    );

    queue.addPassenger(
        Passenger(
            2,
            BusColor::Red
        )
    );

    queue.addPassenger(
        Passenger(
            3,
            BusColor::Red
        )
    );

    queue.addPassenger(
        Passenger(
            4,
            BusColor::Red
        )
    );

    std::vector<Bus> buses{
        redBus,
        blueBus
    };

    std::vector<Platform> platforms{
        slot
    };

    GameState state(
        board,
        buses,
        platforms,
        queue
    );

    auto destination =
        MoveValidator::
            getValidMoveDestination(
                state,
                1
            );

    std::cout
        << "Destino encontrado: "
        << (destination.has_value()
            ? "SIM"
            : "NAO")
        << "\n";
}