#include <iostream>
#include <cassert>

#include "../engine/GameState.h"

void runGameplayTest04()
{
    std::cout
        << "\n=== GAMEPLAY TEST 04 ===\n";

    Board board(
        8,
        8
    );

    Bus redBus(
        1,
        {2,7},
        Direction::Right,
        BusColor::Red,
        4,
        2,
        false,
        0
    );

    Bus blueBus(
        2,
        {5,7},
        Direction::Right,
        BusColor::Blue,
        2,
        2,
        false,
        0
    );

    Platform redSlot(
        1,
        {2,7},
        Direction::Left,
        true,
        1
    );

    Platform blueSlot(
        2,
        {5,7},
        Direction::Left,
        true,
        2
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
            BusColor::Blue
        )
    );

    queue.addPassenger(
        Passenger(
            4,
            BusColor::Blue
        )
    );

    queue.addPassenger(
        Passenger(
            5,
            BusColor::Red
        )
    );

    queue.addPassenger(
        Passenger(
            6,
            BusColor::Red
        )
    );

    std::vector<Bus> buses{
        redBus,
        blueBus
    };

    std::vector<Platform> platforms{
        redSlot,
        blueSlot
    };

    GameState state(
        board,
        buses,
        platforms,
        queue
    );

    state =
        state.processBoarding();

    auto red =
        state.findBusById(1);

    auto blue =
        state.findBusById(2);

    std::cout
        << "Red passageiros: "
        << red->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Blue passageiros: "
        << blue->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Red partiu: "
        << (red->isDeparted()
            ? "SIM"
            : "NAO")
        << "\n";

    std::cout
        << "Blue partiu: "
        << (blue->isDeparted()
            ? "SIM"
            : "NAO")
        << "\n";

    std::cout
        << "Fila restante: "
        << state
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    std::cout
        << "Vitoria: "
        << (state.isVictory()
            ? "SIM"
            : "NAO")
        << "\n";
}