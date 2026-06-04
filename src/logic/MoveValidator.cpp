#include "MoveValidator.h"

bool MoveValidator::isPlatformCompatible(
    const Platform& platform
)
{
    return !platform.isOccupied();
}

std::optional<Position>
MoveValidator::getValidMoveDestination(
    const GameState& state,
    int busId
)
{
    auto busOpt =
        state.findBusById(
            busId
        );

    if (!busOpt.has_value())
    {
        return std::nullopt;
    }

    Bus bus =
        busOpt.value();

    if (bus.isDeparted())
    {
        return std::nullopt;
    }

    if (
        state.isBusOnPlatform(
            bus.getId()
        )
    )
    {
        return std::nullopt;
    }

    Position front =
        bus.occupiedCells().back();

    Position delta =
        directionDelta(
            bus.getDirection()
        );

    Position current =
        front;

    while (true)
    {
        current =
            current + delta;

        if (
            !state.getBoard()
                .isInside(current)
        )
        {
            return std::nullopt;
        }

        if (
            state.isCellOccupied(
                current
            )
        )
        {
            return std::nullopt;
        }

        for (
            const Platform& platform :
            state.getPlatforms()
        )
        {
            if (
                platform.getPosition()
                ==
                current
            )
            {
                if (
                    isPlatformCompatible(
                        platform
                    )
                )
                {
                    return current;
                }
            }
        }
    }
}

std::vector<int>
MoveValidator::getMovableBuses(
    const GameState& state
)
{
    std::vector<int> movable;

    for (
        const Bus& bus :
        state.getBuses()
    )
    {
        if (
            bus.isDeparted()
        )
        {
            continue;
        }

        auto destination =
            getValidMoveDestination(
                state,
                bus.getId()
            );

        if (
            destination.has_value()
        )
        {
            movable.push_back(
                bus.getId()
            );
        }
    }

    return movable;
}

bool MoveValidator::isDeadlock(
    const GameState& state
)
{
    if (
        state.isVictory()
    )
    {
        return false;
    }

    auto movable =
        getMovableBuses(
            state
        );

    return movable.empty();
}