#include "Persistence.h"

Persistence::Persistence()
    : m_settings()
{
}

int Persistence::unlockedLevel() const
{
    return m_settings.value("progress/unlockedLevel", 0).toInt();
}

void Persistence::setUnlockedLevel(int level)
{
    if (level > unlockedLevel()) {
        m_settings.setValue("progress/unlockedLevel", level);
    }
}

int Persistence::bestScore(int level) const
{
    return m_settings.value(QString("levels/%1/bestScore").arg(level), 0).toInt();
}

void Persistence::setBestScore(int level, int score)
{
    if (score > bestScore(level)) {
        m_settings.setValue(QString("levels/%1/bestScore").arg(level), score);
    }
}

int Persistence::bestTime(int level) const
{
    return m_settings.value(QString("levels/%1/bestTime").arg(level), 0).toInt();
}

void Persistence::setBestTime(int level, int seconds)
{
    const int current = bestTime(level);
    if (current == 0 || seconds < current) {
        m_settings.setValue(QString("levels/%1/bestTime").arg(level), seconds);
    }
}
