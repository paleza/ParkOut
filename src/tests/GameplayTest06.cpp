#include <iostream>
#include <cassert>

#include "../engine/GameState.h"
#include "../logic/MoveValidator.h"

void runGameplayTest06()
{
    std::cout
        << "\n=== GAMEPLAY TEST 06 ===\n";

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

    Move move(
        1,
        redBus.getPosition(),
        destination.value(),
        1
    );

    GameState moved =
        state.applyMove(
            move
        );

    auto movedBus =
        moved.findBusById(
            1
        );

    std::cout
        << "Depois do movimento:\n";

    std::cout
        << "Passageiros bordo: "
        << movedBus->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Fila: "
        << moved
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    GameState restored =
        moved.applyUndo();

    auto restoredBus =
        restored.findBusById(
            1
        );

    std::cout
        << "\nDepois do undo:\n";

    std::cout
        << "Posicao: "
        << restoredBus
               ->getPosition()
               .row
        << ","
        << restoredBus
               ->getPosition()
               .col
        << "\n";

    std::cout
        << "Passageiros bordo: "
        << restoredBus
               ->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Fila: "
        << restored
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    std::cout
        << "Bus no slot: "
        << (restored
                .isBusOnPlatform(
                    1
                )
            ? "SIM"
            : "NAO")
        << "\n";

    std::cout
        << "Departed: "
        << (restoredBus
                ->isDeparted()
            ? "SIM"
            : "NAO")
        << "\n";
}