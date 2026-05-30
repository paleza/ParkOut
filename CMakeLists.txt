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
        src/engine/Move.cpp
        src/engine/Direction.cpp
        src/engine/GameState.cpp
)

target_include_directories(ParkOut PRIVATE
        src/engine
)