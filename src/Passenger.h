#pragma once

#include <QColor>
#include <QString>

class Passenger {
public:
    Passenger() = default;
    Passenger(QString id, QColor color);

    QString id;
    QColor color;
    bool boarded = false;
};
