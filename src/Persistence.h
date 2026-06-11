#pragma once

#include <QSettings>

class Persistence {
public:
    Persistence();

    int unlockedLevel() const;
    void setUnlockedLevel(int level);
    int bestScore(int level) const;
    void setBestScore(int level, int score);
    int bestTime(int level) const;
    void setBestTime(int level, int seconds);

private:
    QSettings m_settings;
};
