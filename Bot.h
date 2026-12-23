#ifndef BOT_H
#define BOT_H

#include "Board.h"
#include "Position.h"
#include "Event.h"
#include "Direction.h"
#include "Wall.h"

class Bot{
public:
    Bot(EventDispatcher<StepEvent>& sd, EventDispatcher<WallEvent>& wd);
    Position chooseMove(const Board& board);

    bool chooseWall(const Board& board, int botId, int playerId, Wall& outwall);

    void chooseAction(const Board& board);
private:
    EventDispatcher<StepEvent>& stepDispatcher;
    EventDispatcher<WallEvent>& wallDispatcher;
    Direction directionFromPositions(Position from, Position to);
};

#endif