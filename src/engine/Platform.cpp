#include "Platform.h"

Platform::Platform(
    int id,
    Position position,
    Direction facing,
    bool occupied,
    int occupyingBusId
)
    : id(id),
      position(position),
      facing(facing),
      occupied(occupied),
      occupyingBusId(occupyingBusId)
{
}

int Platform::getId() const
{
    return id;
}

Position Platform::getPosition() const
{
    return position;
}

Direction Platform::getFacing() const
{
    return facing;
}

bool Platform::isOccupied() const
{
    return occupied;
}

int Platform::getOccupyingBusId() const
{
    return occupyingBusId;
}

Platform Platform::withOccupied(
    bool occupied
) const
{
    Platform copy = *this;

    copy.occupied = occupied;

    return copy;
}

Platform Platform::withOccupyingBus(
    int busId
) const
{
    Platform copy = *this;

    copy.occupyingBusId = busId;

    copy.occupied =
        (busId != -1);

    return copy;
}