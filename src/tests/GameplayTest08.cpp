#include <cassert>
#include <iostream>

#include "../src/engine/GameState.h"
#include "../src/logic/MoveValidator.h"

void runGameplayTest08()
{
    std::cout
        << "\n\n=== GAMEPLAY TEST 08 ===\n";

    Board board(
        8,
        8
    );

    Bus redBus(
        1,
        {2,1},
        Direction::Right,
        BusColor::Red,
        2,
        2
    );

    Bus blueBus(
        2,
        {5,1},
        Direction::Right,
        BusColor::Blue,
        2,
        2
    );

    Platform redSlot(
        1,
        {2,7},
        Direction::Left
    );

    Platform blueSlot(
        2,
        {5,7},
        Direction::Left
    );

    PassengerQueue queue;

    queue.addPassenger(
        Passenger(
            1,
            BusColor::Blue
        )
    );

    queue.addPassenger(
        Passenger(
            2,
            BusColor::Blue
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

    GameState state(
        board,
        {
            redBus,
            blueBus
        },
        {
            redSlot,
            blueSlot
        },
        queue
    );

    auto redDestination =
        MoveValidator
            ::getValidMoveDestination(
                state,
                1
            );

    assert(
        redDestination.has_value()
    );

    state =
        state.applyMove(
            Move(
                1,
                {2,1},
                redDestination.value(),
                1
            )
        );

    auto blueDestination =
        MoveValidator
            ::getValidMoveDestination(
                state,
                2
            );

    assert(
        blueDestination.has_value()
    );

    state =
        state.applyMove(
            Move(
                2,
                {5,1},
                blueDestination.value(),
                2
            )
        );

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
        << (
            red->isDeparted()
            ? "SIM"
            : "NAO"
        )
        << "\n";

    std::cout
        << "Blue partiu: "
        << (
            blue->isDeparted()
            ? "SIM"
            : "NAO"
        )
        << "\n";

    std::cout
        << "Fila restante: "
        << state
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    std::cout
        << "Vitoria: "
        << (
            state.isVictory()
            ? "SIM"
            : "NAO"
        )
        << "\n";
}