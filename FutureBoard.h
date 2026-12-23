#ifndef FUTUREBOARD_H
#define FUTUREBOARD_H

#include "Board.h"
#include "Wall.h"
#include "Event.h"


enum Mode {
    MOVE,
    WALL
};

class FutureBoard{
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};
    EventDispatcher<WallEvent> wallDispatcher;
    EventDispatcher<StepEvent> stepDispatcher;

    Board& board;
    int mode = MOVE;
    int cursorX = 4;
    int cursorY = 4;
    int direction=-1;
    Orientation orient = Orientation::Horizontal;
public:
    //конструктор
    FutureBoard(Board& original);

    void setMode(int m);
    void setOrientation(Orientation o);
    int getMode() const;
    int getCursorX() const;
    int getCursorY() const;
    Orientation getOrientation() const;
    int getDirection() const;
    void cursorMove(int dir);
    void movePlayer(int dir);
    void move(int dir);

    void apply();

    //постановка стены
    void handleWall(const WallEvent& e);

    //шаг
    void handleStep(const StepEvent& e);
};
#endif