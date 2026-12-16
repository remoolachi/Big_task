#ifndef BOT_H
#define BOT_H

#include "Board.h"
#include "Position.h"
#include "Exception.h"
#include "Event.h"
#include "Direction.h"
#include "Rules.h"
#include "FutureBoard.h"
#include "Wall.h"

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
    bool chooseWall(const Board& board, int botId, int playerId,Wall& outwall){
        int botDist = Rules::pathLength(board.getGraph(),board.getPlayer(botId).getPosition(),board.getPlayer(botId).getGoal());
        int playerDist=Rules::pathLength(board.getGraph(),board.getPlayer(playerId).getPosition(),board.getPlayer(playerId).getGoal());
        bool f=false;
        for(int x=0;x<8;x++){
            for(int y=0;y<8;y++){
                for(int orientation=0;orientation<2;orientation++){
                    Orientation orient;
                    if(orientation==0){
                        orient=Orientation::Horizontal;
                    }
                    else{
                        orient=Orientation::Vertical;
                    }
                    Wall w(Position(x, y), orient);
                    if(!Rules::canPlaceWall(board,w)){
                        continue;
                    }
                    FutureBoard fb(board);
                    fb.futureWall(w);
                    int newbotDist = Rules::pathLength(fb.getGraph(),fb.getPlayer(botId).getPosition(),fb.getPlayer(botId).getGoal());
                    int newplayerDist=Rules::pathLength(fb.getGraph(),fb.getPlayer(playerId).getPosition(),fb.getPlayer(playerId).getGoal());
                    if(newplayerDist==INF){
                        continue;
                    }
                    if(newbotDist>botDist){
                        continue;
                    }
                    if (newplayerDist > playerDist){
                        playerDist = newplayerDist;
                        outwall = w;
                        f = true;
                    }

                }
            }
        }
        return f;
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
        if(playerDist<botDist){
            Wall bestWall(Position(0,0),Orientation::Horizontal);
            if (chooseWall(board, botId, playerId, bestWall)){
                wallDispatcher.dispatch(WallEvent(bestWall.getPosition(),bestWall.getOrientation()));
                return;
            }
        }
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
void Bot_test(){
    try{
        EventDispatcher<StepEvent> sd;
        EventDispatcher<WallEvent> wd;
        Bot bot(sd, wd);
//chooseMove для игрока 1 в (4,1)
        Board b;
        Position step = bot.chooseMove(b);
        if (!step.isEqual(Position(4, 1))){
            std::cout << "1: ";
            throw ExceptionNoPath();
        }
//chooseMove для игрока 2 в (4,7)
        b.SwitchPlayer();
        step = bot.chooseMove(b);
        if (!step.isEqual(Position(4, 7))){
            std::cout << "2: ";
            throw ExceptionNoPath();
        }
//chooseAction не падает
        Board b2;
        bot.chooseAction(b2);
//ChooseWall находит стенку
        Board b3;
        b3.getPlayer(2).movePosition(Position(4, 3));
        Wall w(Position(0, 0), Orientation::Horizontal);
        if (!bot.chooseWall(b3, 1, 2, w)){
            std::cout << "3: ";
            throw ExceptionInvalidWall();
        }
        std::cout << "Bot: OK" << std::endl;
    }
    catch (const Exception& e){
        std::cout << e.error() << std::endl;
    }
}
#endif