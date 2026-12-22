#ifndef FUTUREBOARD_H
#define FUTUREBOARD_H

#include "Board.h"
#include "Wall.h"
#include "Rules.h"
#include "Exception.h"
#include "Event.h"
#include "Rules.h"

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
    FutureBoard(Board& original) : board(original) {
        wallDispatcher.subscribe([this](const WallEvent& e){this->handleWall(e);});
        stepDispatcher.subscribe([this](const StepEvent& e){this->handleStep(e);});
    }

    void setMode(int m){
        mode=m;
    }

    void setOrientation(Orientation o) {
        orient = o;
    }

    int getMode() const {
        return mode;
    }
    int getCursorX() const {
        return cursorX;
    }
    int getCursorY() const {
        return cursorY;
    }
    Orientation getOrientation() const {
        return orient;
    }
    int getDirection() const {
        return direction;
    }

    void cursorMove(int dir){
        switch (dir) {
            case UP: cursorY += 1; break;
            case DOWN: cursorY -= 1; break;
            case LEFT: cursorX -= 1; break;
            case RIGHT: cursorX += 1; break;
        }
    }

    void movePlayer(int dir) {
        direction = dir;
    }

    void move(int dir) {
        if (mode == MOVE) {
            movePlayer(dir);
        }
        else {
            cursorMove(dir);
        }
    }

    void apply() {
        if(mode == WALL){
            wallDispatcher.dispatch(WallEvent(Position(cursorX,cursorY),orient));
        }
        else {
            stepDispatcher.dispatch(StepEvent(direction));
        }
    }

    //постановка стены
    void handleWall(const WallEvent& e){
        Wall wall(e.pos, e.orient);
        if (!Rules::canPlaceWall(board, wall)){
            throw ExceptionInvalidWall();
        }

        board.AddWall(wall);
        board.SwitchPlayer();
        mode = MOVE;
        cursorX=4;
        cursorY=4;
        direction=-1;
    }

    //шаг
    void handleStep(const StepEvent& e){
        if(e.direction == -1){
            throw ExceptionNoPath();
        }
        Position from = board.getCurrentPlayer().getPosition();
        Position to = from;

        switch (e.direction) {
            case UP:    to.y += 1; break;
            case DOWN:  to.y -= 1; break;
            case LEFT:  to.x -= 1; break;
            case RIGHT: to.x += 1; break;
            default:    throw ExceptionNoPath();
        }

        if (!Rules::canMove(board, board.getGraph(), board.getCurrentPlayer(), to)){
            throw ExceptionNoPath();
        }
        board.MovePlayer(board.getCurrentPlayer().getId(), to);
        board.SwitchPlayer();
        cursorX = 4;
        cursorY = 4;
        direction = -1;
    }
};
#endif