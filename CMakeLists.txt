cmake_minimum_required(VERSION 3.21)

project(ParkOut)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ParkOut
        src/engine/Board.cpp
        src/engine/Bus.cpp
        src/engine/Platform.cpp
        src/app/main.cpp
        src/engine/Level.cpp
        src/engine/Passenger.cpp
        src/logic/MoveValidator.cpp
        src/logic/ScoreCalculator.cpp
        src/logic/DifficultyAnalyzer.cpp
        src/engine/Move.cpp
        src/engine/Direction.cpp
        src/engine/GameState.cpp
        src/logic/MoveValidator.cpp
        src/logic/MoveValidator.h
        src/logic/ScoreCalculator.cpp
        src/logic/ScoreCalculator.h
        src/logic/DifficultyAnalyzer.cpp
        src/logic/DifficultyAnalyzer.h
        src/engine/BusColor.cpp
        src/engine/DirectionUtils.cpp
        src/engine/DirectionUtils.h
)

target_include_directories(ParkOut PRIVATE
        src/engine
)