cmake_minimum_required(VERSION 3.21)

project(ParkOut)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =========================
# MOTOR DO JOGO
# =========================

add_executable(ParkOut

        src/app/main.cpp

        src/engine/Board.cpp
        src/engine/Bus.cpp
        src/engine/Platform.cpp
        src/engine/Level.cpp
        src/engine/Passenger.cpp
        src/engine/Move.cpp
        src/engine/Direction.cpp
        src/engine/GameState.cpp
        src/engine/BusColor.cpp
        src/engine/DirectionUtils.cpp

        src/logic/MoveValidator.cpp
        src/logic/ScoreCalculator.cpp
        src/logic/DifficultyAnalyzer.cpp

        src/controller/GameController.cpp
)

target_include_directories(ParkOut PRIVATE
        src
        src/engine
        src/logic
        src/controller
)

# =========================
# TESTES
# =========================

add_executable(ParkOutTests

        src/tests/TestRunner.cpp
        src/tests/MoveValidatorTests.cpp
        src/tests/GameStateTests.cpp
        src/tests/ScoreCalculatorTests.cpp

        src/engine/Board.cpp
        src/engine/Bus.cpp
        src/engine/Platform.cpp
        src/engine/Level.cpp
        src/engine/Passenger.cpp
        src/engine/Move.cpp
        src/engine/Direction.cpp
        src/engine/GameState.cpp
        src/engine/BusColor.cpp
        src/engine/DirectionUtils.cpp

        src/logic/MoveValidator.cpp
        src/logic/ScoreCalculator.cpp
        src/logic/DifficultyAnalyzer.cpp
        src/tests/BusTests.cpp
        src/tests/CollisionTests.cpp
        src/tests/MoveValidatorBlockedTests.cpp
        src/tests/PlatformTests.cpp
)

target_include_directories(ParkOutTests PRIVATE
        src
        src/engine
        src/logic
)