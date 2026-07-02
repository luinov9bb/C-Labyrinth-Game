cmake_minimum_required(VERSION 3.31)
project(Game)

set(CMAKE_CXX_STANDARD 20)
include_directories(lib/oof)
add_executable(Game main.cpp
        src/game/game.cpp
        src/game/character/character.cpp
        src/game/map/map.cpp
)