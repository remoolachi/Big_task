#ifndef GAME_H
#define GAME_H
#include "Board.h"
#include "Keyboard.h"
#include "Event.h"
#include "Render.h"
#include "Bot.h"
#include "FutureBoard.h"


class Game{
private:
    Board board;
    FutureBoard futureBoard;
    EventDispatcher<KeyboardEvent> keyboardDispatcher;
    EventDispatcher<CloseEvent> closeDispatcher;
    EventDispatcher<StepEvent> botStepDispatcher;
    EventDispatcher<WallEvent> botWallDispatcher;
    Keyboard keyboard;
    Render render;
    Bot bot;

    bool shouldClose = false;

public:
    //конструктор
    Game();

    void onKeyboard(const KeyboardEvent& e);
    void run();
};
#endif