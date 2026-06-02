#include "GameController.h"

#include "../logic/MoveValidator.h"

GameController::GameController(
    const Level& level
)
    : currentState(
        level.createInitialState()
      ) {
}

const GameState&
GameController::getState() const
{
    return currentState;
}

bool GameController::moveBus(
    int busId
)
{
    auto destination =
        MoveValidator::getValidMoveDestination(
            currentState,
            busId
        );

    if (!destination.has_value())
    {
        return false;
    }

    auto bus =
        currentState.findBusById(
            busId
        );

    if (!bus.has_value())
    {
        return false;
    }

    Move move(
        busId,
        bus->getPosition(),
        destination.value(),
        -1
    );

    currentState =
        currentState.applyMove(
            move
        );

    return true;
}

bool GameController::undo()
{
    if (currentState
            .getMoveHistory()
            .empty())
    {
        return false;
    }

    currentState =
        currentState.applyUndo();

    return true;
}

bool GameController::isVictory() const
{
    return currentState.isVictory();
}