cmake_minimum_required(VERSION 3.16)

project(CarJamQt6 VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS
        Core
        Gui
        Quick
        Qml
        QuickControls2
        Concurrent
)

get_filename_component(QT_INSTALL_PREFIX "${Qt6_DIR}/../../.." ABSOLUTE)

qt_add_executable(CarJamQt6
    src/main.cpp
    src/Board.cpp
    src/Board.h
    src/Bus.cpp
    src/Bus.h
    src/Passenger.cpp
    src/Passenger.h
    src/Platform.cpp
    src/Platform.h
    src/Level.cpp
    src/Level.h
    src/GameState.cpp
    src/GameState.h
    src/GameController.cpp
    src/GameController.h
    src/Persistence.cpp
    src/Persistence.h
    src/Validation.cpp
    src/Validation.h
)

qt_add_qml_module(CarJamQt6
    URI CarJam
    VERSION 1.0
    QML_FILES
        qml/Main.qml
)

target_link_libraries(CarJamQt6
        PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Quick
        Qt6::Qml
        Qt6::QuickControls2
        Qt6::Concurrent
)

target_compile_definitions(CarJamQt6
        PRIVATE
        QML_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/qml"
        QT_QML_IMPORT_DIR="${QT_INSTALL_PREFIX}/qml"
)

set_target_properties(CarJamQt6 PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)
