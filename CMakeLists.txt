cmake_minimum_required(VERSION 3.15)

project(BIG_TASK)

include(FetchContent)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.22
    GIT_SHALLOW    TRUE
)

set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_OPENGLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)

add_executable(app
Board.cpp
Bot.cpp
Event.cpp
Exception.cpp
FutureBoard.cpp
Game.cpp
Graph.cpp
Keyboard.cpp
main.cpp
Player.cpp
Position.cpp
Render.cpp
Rules.cpp
Wall.cpp
)

target_link_libraries(app PRIVATE SDL3::SDL3)