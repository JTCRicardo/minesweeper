cmake_minimum_required(VERSION 3.29)
project(minesweeper)

set(CMAKE_CXX_STANDARD 20)
set(SFML_DIR "/opt/homebrew/Cellar/sfml/2.6.2/cmake/SFML")
find_package(SFML 2.6 REQUIRED COMPONENTS graphics audio window system)

add_executable(minesweeper minesweeper.cpp
        minesweeper.h
        Button.h
        GameState.h
        Tile.h
        Toolbox.h
        Toolbox.cpp
        Button.cpp
        GameState.cpp
        Tile.cpp)
target_link_libraries(minesweeper sfml-graphics sfml-audio sfml-window sfml-system)