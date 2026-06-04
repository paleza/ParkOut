#include <cassert>
#include <iostream>

#include "../src/controller/GameController.h"

void runGameplayTest09()
{
    std::cout
        << "\n\n=== GAMEPLAY TEST 09 ===\n";

    Board board(
        8,
        8
    );

    Bus bus(
        1,
        {2,1},
        Direction::Right,
        BusColor::Red,
        2,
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

    Level level(
        {
            1,
            "Restart Test",
            "Easy",
            1
        },
        board,
        {
            bus
        },
        {
            slot
        },
        queue
    );

    GameController controller(
        level
    );

    controller.moveBus(
        1
    );

    auto movedBus =
        controller
            .getState()
            .findBusById(1);

    std::cout
        << "Antes restart:\n";

    std::cout
        << "Posicao: "
        << movedBus
               ->getPosition()
               .row
        << ","
        << movedBus
               ->getPosition()
               .col
        << "\n";

    std::cout
        << "Passageiros: "
        << movedBus
               ->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Fila: "
        << controller
               .getState()
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    controller.restart();

    auto restartedBus =
        controller
            .getState()
            .findBusById(1);

    std::cout
        << "\nDepois restart:\n";

    std::cout
        << "Posicao: "
        << restartedBus
               ->getPosition()
               .row
        << ","
        << restartedBus
               ->getPosition()
               .col
        << "\n";

    std::cout
        << "Passageiros: "
        << restartedBus
               ->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Fila: "
        << controller
               .getState()
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    std::cout
        << "Move count: "
        << controller
               .getState()
               .getMoveCount()
        << "\n";

    std::cout
        << "Undo history: "
        << controller
               .getState()
               .getUndoHistory()
               .size()
        << "\n";

    assert(
    restartedBus
        ->getPosition().row
    == 2
);

    assert(
        restartedBus
            ->getPosition().col
        == 1
    );

    assert(
        restartedBus
            ->getPassengersOnBoard()
        == 0
    );

    assert(
        controller
            .getState()
            .getPassengerQueue()
            .countPassengers()
        == 2
    );

    assert(
        controller
            .getState()
            .getMoveCount()
        == 0
    );

    assert(
        controller
            .getState()
            .getUndoHistory()
            .empty()
    );
}