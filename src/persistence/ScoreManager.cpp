#include "ScoreManager.h"

#include <QFile>
#include <QTextStream>

bool ScoreManager::saveBestScore(
    int levelId,
    int score
)
{
    QString fileName =
        QString("score_%1.txt")
        .arg(levelId);

    QFile file(fileName);

    if(!file.open(
        QIODevice::WriteOnly |
        QIODevice::Text))
    {
        return false;
    }

    QTextStream out(&file);

    out << score;

    return true;
}

int ScoreManager::loadBestScore(
    int levelId
)
{
    QString fileName =
        QString("score_%1.txt")
        .arg(levelId);

    QFile file(fileName);

    if(!file.open(
        QIODevice::ReadOnly |
        QIODevice::Text))
    {
        return 0;
    }

    QTextStream in(&file);

    int score;

    in >> score;

    return score;
}