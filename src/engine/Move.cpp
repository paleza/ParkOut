#include "Move.h"

Move::Move(int busId,
           Position fromPosition,
           Position toPosition,
           int platformId)
    : busId(busId),
      fromPosition(fromPosition),
      toPosition(toPosition),
      platformId(platformId) {
}

int Move::getBusId() const {
    return busId;
}

Position Move::getFromPosition() const {
    return fromPosition;
}

Position Move::getToPosition() const {
    return toPosition;
}

int Move::getPlatformId() const {
    return platformId;
}

bool Move::reachesPlatform() const {
    return platformId != -1;
}