#pragma once

#include <QColor>
#include <QString>

class Platform {
public:
    Platform() = default;
    Platform(QString id, int row, int col, QColor color);

    QString id;
    int row = 0;
    int col = 0;
    QColor color;
    QString occupiedBy;

    bool isFree() const;
};
