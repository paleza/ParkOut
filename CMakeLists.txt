cmake_minimum_required(VERSION 3.21)

project(ParkOut)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ParkOut
        src/core/Board.cpp
        src/core/Bus.cpp
        src/core/Platform.cpp
        src/main.cpp
)

target_include_directories(ParkOut PRIVATE
        src/core
)