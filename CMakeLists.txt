cmake_minimum_required(VERSION 3.10)

project(BIG_TASK)

find_package(SDL2 REQUIRED)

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

if(TARGET SDL2::SDL2main)
    target_link_libraries(app PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(app PRIVATE SDL2::SDL2)