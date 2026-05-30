#pragma once

#include "BusColor.h"

class Passenger {
private:
    int id;
    BusColor color;

public:
    Passenger(int id,
              BusColor color);

    int getId() const;

    BusColor getColor() const;
};