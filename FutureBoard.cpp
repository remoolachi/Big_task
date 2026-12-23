#include "FutureBoard.h"
#include "Rules.h"
#include "Exception.h"
#include "Rules.h"
#include "Direction.h"
FutureBoard::FutureBoard(Board& original) : board(original) {
    wallDispatcher.subscribe([this](const WallEvent& e){this->handleWall(e);});
    stepDispatcher.subscribe([this](const StepEvent& e){this->handleStep(e);});
}

void FutureBoard::setMode(int m){
    mode=m;
}

void FutureBoard::setOrientation(Orientation o) {
    orient = o;
}

int FutureBoard::getMode() const {
    return mode;
}
int FutureBoard::getCursorX() const {
    return cursorX;
}
int FutureBoard::getCursorY() const {
    return cursorY;
}
Orientation FutureBoard::getOrientation() const {
    return orient;
}
int FutureBoard::getDirection() const {
    return direction;
}

void FutureBoard::cursorMove(int dir){
    switch (dir) {
        case UP: cursorY += 1; break;
        case DOWN: cursorY -= 1; break;
        case LEFT: cursorX -= 1; break;
        case RIGHT: cursorX += 1; break;
    }
}

void FutureBoard::movePlayer(int dir) {
    direction = dir;
}

void FutureBoard::move(int dir) {
    if (mode == MOVE) {
        movePlayer(dir);
    }
    else {
        cursorMove(dir);
    }
}

void FutureBoard::apply() {
    if(mode == WALL){
        wallDispatcher.dispatch(WallEvent(Position(cursorX,cursorY),orient));
    }
    else {
        stepDispatcher.dispatch(StepEvent(direction));
    }
}

//постановка стены
void FutureBoard::handleWall(const WallEvent& e){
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
void FutureBoard::handleStep(const StepEvent& e){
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

