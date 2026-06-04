#pragma once

#include <optional>
#include <string>

#include "../engine/Level.h"

class LevelLoader
{
public:

    static std::optional<Level>
    loadLevel(
        const std::string& path
    );
};