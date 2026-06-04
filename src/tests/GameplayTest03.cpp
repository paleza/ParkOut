#include <iostream>
#include <cassert>

#include "../engine/GameState.h"
#include "../logic/MoveValidator.h"

void runGameplayTest03()
{
    std::cout
        << "\n=== GAMEPLAY TEST 03 ===\n";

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
            BusColor::Blue
        )
    );

    queue.addPassenger(
        Passenger(
            4,
            BusColor::Red
        )
    );

    queue.addPassenger(
        Passenger(
            5,
            BusColor::Red
        )
    );

    std::vector<Bus> buses{
        redBus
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

    assert(
        destination.has_value()
    );

    Move move(
        1,
        redBus.getPosition(),
        destination.value(),
        1
    );

    state =
        state.applyMove(
            move
        );

    auto bus =
        state.findBusById(
            1
        );

    std::cout
        << "Passageiros a bordo: "
        << bus->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Bus partiu: "
        << (bus->isDeparted()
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
        << "Bus estacionado no slot: "
        << (state.isBusOnPlatform(1)
            ? "SIM"
            : "NAO")
        << "\n";

    const auto& passengers =
        state.getPassengerQueue()
             .getPassengers();

    std::cout
        << "Fila actual: ";

    for (const auto& p :
         passengers)
    {
        switch (p.getColor())
        {
            case BusColor::Red:
                std::cout << "Red ";
                break;

            case BusColor::Blue:
                std::cout << "Blue ";
                break;

            case BusColor::Green:
                std::cout << "Green ";
                break;

            case BusColor::Yellow:
                std::cout << "Yellow ";
                break;
        }
    }

    std::cout << "\n";
}