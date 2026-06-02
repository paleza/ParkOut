#pragma once

#include <string>

class ScoreManager {
public:
    static bool saveBestScore(
        int levelId,
        int score
    );

    static int loadBestScore(
        int levelId
    );
};