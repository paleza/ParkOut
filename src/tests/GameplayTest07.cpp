#include <cassert>
#include <iostream>

#include "../src/engine/GameState.h"
#include "../src/logic/MoveValidator.h"

void runGameplayTest07()
{
    std::cout
        << "\n\n=== GAMEPLAY TEST 07 ===\n";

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

    /*
     * PASSO 1
     * RED vai para o slot
     */

    auto redDestination =
        MoveValidator
            ::getValidMoveDestination(
                state,
                1
            );

    assert(
        redDestination.has_value()
    );

    Move redMove(
        1,
        {2,1},
        redDestination.value(),
        1
    );

    state =
        state.applyMove(
            redMove
        );

    auto redAfterStep1 =
        state.findBusById(1);

    std::cout
        << "Depois de estacionar Red:\n";

    std::cout
        << "Red passageiros: "
        << redAfterStep1
               ->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Fila: "
        << state
               .getPassengerQueue()
               .countPassengers()
        << "\n";

    /*
     * ESPERADO
     *
     * Red passageiros = 0
     * fila = 4
     */

    /*
     * PASSO 2
     * BLUE vai para o slot
     */

    auto blueDestination =
        MoveValidator
            ::getValidMoveDestination(
                state,
                2
            );

    assert(
        blueDestination.has_value()
    );

    Move blueMove(
        2,
        {5,1},
        blueDestination.value(),
        2
    );

    state =
        state.applyMove(
            blueMove
        );

    auto redFinal =
        state.findBusById(1);

    auto blueFinal =
        state.findBusById(2);

    std::cout
        << "\nEstado final:\n";

    std::cout
        << "Red passageiros: "
        << redFinal
               ->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Blue passageiros: "
        << blueFinal
               ->getPassengersOnBoard()
        << "\n";

    std::cout
        << "Red partiu: "
        << (
            redFinal->isDeparted()
            ? "SIM"
            : "NAO"
        )
        << "\n";

    std::cout
        << "Blue partiu: "
        << (
            blueFinal->isDeparted()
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