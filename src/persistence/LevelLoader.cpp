#include "LevelLoader.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "../engine/BusColor.h"
#include "../engine/DirectionUtils.h"
#include "../engine/Passenger.h"

std::optional<Level>
LevelLoader::loadLevel(
    const std::string& path
)
{
    QFile file(
        QString::fromStdString(path)
    );

    if(!file.open(QIODevice::ReadOnly))
    {
        return std::nullopt;
    }

    QByteArray data =
        file.readAll();

    QJsonDocument document =
        QJsonDocument::fromJson(data);

    QJsonObject root =
        document.object();

    LevelInfo info;

    info.id =
        root["id"].toInt();

    info.name =
        root["name"].toString()
            .toStdString();

    info.difficulty =
        root["difficulty"].toString()
            .toStdString();

    info.minMoves =
        root["minMoves"].toInt();

    Board board(
        root["rows"].toInt(),
        root["cols"].toInt()
    );

    std::vector<Bus> buses;

    QJsonArray busesArray =
        root["buses"].toArray();

    for(const auto& busValue : busesArray)
    {
        QJsonObject busObj =
            busValue.toObject();

        buses.emplace_back(
            busObj["id"].toInt(),
            Position{
                busObj["row"].toInt(),
                busObj["col"].toInt()
            },
            stringToDirection(
                busObj["direction"]
                    .toString()
                    .toStdString()
            ),
            stringToBusColor(
                busObj["color"]
                    .toString()
                    .toStdString()
            ),
            busObj["capacity"].toInt(),
            busObj["size"].toInt()
        );
    }

    std::vector<Platform> platforms;

    QJsonArray platformsArray =
        root["platforms"].toArray();

    for(const auto& platformValue :
        platformsArray)
    {
        QJsonObject platformObj =
            platformValue.toObject();

        Platform platform(
            platformObj["id"].toInt(),
            Position{
                platformObj["row"].toInt(),
                platformObj["col"].toInt()
            },
            stringToDirection(
                platformObj["facing"]
                    .toString()
                    .toStdString()
            )
        );

        QJsonArray passengers =
            platformObj["passengers"]
                .toArray();

        int passengerId = 1;

        for(const auto& p : passengers)
        {
            platform.addPassenger(
                Passenger(
                    passengerId++,
                    stringToBusColor(
                        p.toString()
                            .toStdString()
                    )
                )
            );
        }

        platforms.push_back(platform);
    }

    return Level(
        info,
        board,
        buses,
        platforms
    );
}