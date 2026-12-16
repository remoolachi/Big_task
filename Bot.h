#ifndef BOT_H
#define BOT_H

#include "Board.h"
#include "Position.h"
#include "Exception.h"
#include "Event.h"
#include "Direction.h"

class Bot{
public:
    Bot(EventDispatcher<StepEvent>& sd, EventDispatcher<WallEvent>& wd) : stepDispatcher(sd), wallDispatcher(wd) {}

    void chooseAction(const Board& board){
    }
private:
    EventDispatcher<StepEvent>& stepDispatcher;
    EventDispatcher<WallEvent>& wallDispatcher;
    Direction directionFromPositions(Position from, Position to){
        int dx = to.x - from.x;
        int dy = to.y - from.y;
        if (dx == 0 && dy == 1){
            return UP;
        }
        if (dx == 0 && dy == -1){
            return DOWN;
        }
        if (dx == -1 && dy == 0){
            return LEFT;
        }
        if (dx == 1 && dy == 0){
            return RIGHT;
        }
        throw ExceptionOutOfRange();
    }
};

#endif