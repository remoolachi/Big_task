#ifndef BOT_H
#define BOT_H

#include "Board.h"
#include "Position.h"
#include "Exception.h"
#include "Event.h"
#include "Direction.h"
#include "Rules.h"

class Bot{
public:
    Bot(EventDispatcher<StepEvent>& sd, EventDispatcher<WallEvent>& wd) : stepDispatcher(sd), wallDispatcher(wd) {}
    Position chooseMove(const Board& board){
        const Player& me = board.getCurrentPlayer();
        Position from = me.getPosition();
        int goal = me.getGoal();

        int dx[4] = {0, 0, -1, 1};
        int dy[4] = {1, -1, 0, 0};

        Position best(INF, INF);
        int bestDist = INF;

        for (int dir = 0; dir < 4; dir++){
            Position next(from.x + dx[dir], from.y + dy[dir]);
            if (next.x < 0 || next.x >= 9 || next.y < 0 || next.y >= 9){
                continue;
            }
            if (!board.getGraph().hasEdge(from, next)){
                continue;
            }
            Position target = next;
            const Player* other = board.getPlayerAtSquare(next);
            if (other != nullptr && other->getId() != me.getId()){
                Position jump(next.x + dx[dir], next.y + dy[dir]);
                if (jump.x < 0 || jump.x >= 9 || jump.y < 0 || jump.y >= 9){
                    continue;
                }
                if (board.getPlayerAtSquare(jump) != nullptr){
                    continue;
                }
                if (!board.getGraph().hasEdge(next, jump)){
                    continue;
                }
                target = jump;
            }

            int d = Rules::pathLength(board.getGraph(), target, goal);
            if (d < bestDist){
                bestDist = d;
                best = target;
            }
        }
        return best;
    }
    void chooseAction(const Board& board){
        const Player& bot = board.getCurrentPlayer();
        int botId = bot.getId();
        int playerId = 0;
        if(botId==1){
            playerId = 2;
        }
        else{
            playerId = 1;
        }
        const Player& player = board.getPlayer(playerId);

        int botDist = Rules::pathLength(board.getGraph(),bot.getPosition(),bot.getGoal());
        int playerDist=Rules::pathLength(board.getGraph(),player.getPosition(),player.getGoal());
        if(playerDist<botDist){}
        Position step = chooseMove(board);
        if(step.isEqual(Position(INF,INF))){
            throw ExceptionNoPath();
        }
        Direction d=directionFromPositions(bot.getPosition(),step);
        stepDispatcher.dispatch(StepEvent(d));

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