#include "MoveValidator.h"

bool MoveValidator::isPlatformCompatible(
    const Platform& platform,
    const Bus& bus
)
{
    if (platform.isOccupied()) {
        return false;
    }

    auto passengers =
        platform.getPassengersOfColor(
            bus.getColor()
        );

    return !passengers.empty();
}

std::optional<Position>
MoveValidator::getValidMoveDestination(
    const GameState& state,
    int busId
)
{
    auto busOpt =
        state.findBusById(busId);

    if (!busOpt.has_value()) {
        return std::nullopt;
    }

    Bus bus = busOpt.value();

    if (bus.isDeparted()) {
        return std::nullopt;
    }

    Position delta =
        directionDelta(
            bus.getDirection()
        );

    Position current =
        bus.getPosition();

    while (true)
    {
        current = current + delta;

        if (!state.getBoard().isInside(current))
        {
            return std::nullopt;
        }

        if (state.isCellOccupied(current))
        {
            return std::nullopt;
        }

        for (const Platform& platform :
             state.getPlatforms())
        {
            if (platform.getPosition() == current)
            {
                if (isPlatformCompatible(
                        platform,
                        bus))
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

    for (const Bus& bus :
         state.getBuses())
    {
        if (bus.isDeparted()) {
            continue;
        }

        auto destination =
            getValidMoveDestination(
                state,
                bus.getId()
            );

        if (destination.has_value())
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
    if (state.isVictory()) {
        return false;
    }

    auto movable =
        getMovableBuses(state);

    return movable.empty();
}