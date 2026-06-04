cmake_minimum_required(VERSION 3.21)

project(ParkOut)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "/Users/thiagorodrigues/Qt/6.11.1/macos")

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
)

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
        src/engine/PassengerQueue.cpp
        src/engine/PassengerQueue.h
)

target_include_directories(ParkOut PRIVATE
        src
        src/engine
        src/logic
        src/controller
)

target_link_libraries(ParkOut PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
)

# =========================
# TESTES
# =========================

add_executable(ParkOutTests

        src/tests/TestRunner.cpp
        src/controller/GameController.cpp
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
        src/engine/PassengerQueue.cpp
        src/logic/MoveValidator.cpp
        src/logic/ScoreCalculator.cpp
        src/logic/DifficultyAnalyzer.cpp
        src/tests/GameplayTest01.cpp
        src/tests/GameplayTest02.cpp
        src/tests/GameplayTest03.cpp
        src/tests/GameplayTest04.cpp
        src/tests/GameplayTest05.cpp
        src/tests/GameplayTest06.cpp
        src/tests/GameplayTest07.cpp
        src/tests/GameplayTest08.cpp
        src/tests/GameplayTest09.cpp
)

target_include_directories(ParkOutTests PRIVATE
        src
        src/engine
        src/logic
)