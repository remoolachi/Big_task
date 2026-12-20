#ifndef RULES_H
#define RULES_H
#include <queue>
#include <cmath>
#include "Graph.h"
#include "Board.h"
#include "Player.h"
#include "Exception.h"
#include "Position.h"
#define INF 1e6

class Rules{
public:
    static int pathLength(const Graph& graph,const Position& start, int goal){
        bool visited[9][9]= {false};
        int dist[9][9];
        for(int i=0;i<9;i++){
            for(int j=0;j<9;j++){
                dist[i][j]=INF;
            }
        }
        std::queue<Position> q;
        q.push(start);
        visited[start.x][start.y]=true;
        dist[start.x][start.y]=0;

        int dx[4]={0,0,-1,1};
        int dy[4]={1,-1,0,0};
        while(!q.empty()){
            Position curr=q.front();
            q.pop();
            if(curr.y == goal){
                return dist[curr.x][curr.y];
            }
            
            for(int dir=0;dir<4;dir++){
                Position next(curr.x + dx[dir],curr.y + dy[dir]);
                if(next.x<0 || next.x>=9 || next.y<0 || next.y>=9){
                    continue;
                }
                if(visited[next.x][next.y]){
                    continue;
                }
                if(!graph.hasEdge(curr,next)){
                    continue;
                }
                visited[next.x][next.y]=true;
                dist[next.x][next.y] = dist[curr.x][curr.y] + 1;
                q.push(next);
            }
        }
        return INF;
    }
    static bool pathExists(const Graph& graph,const Position& start, int goal){
        return pathLength(graph,start,goal)!=INF;
    }

    static bool canMove(const Board& board, const Graph& graph, const Player& player, Position to){
        Position from = player.getPosition();

        if (to.x < 0 || to.x >= 9 || to.y < 0 || to.y >= 9) {
            return false;
        }

        if (!from.isNeighbor(to)){
            return false;
        }

        if (!graph.hasEdge(from, to)){
            return false;
        }

        const Player* other = board.getPlayerAtSquare(to);
        if (other != nullptr && other->getId() != player.getId()){
            int dx =to.x -from.x;
            int dy=to.y - from.y;
            Position jump(to.x + dx,to.y+dy);
            if (jump.x<0 || jump.x>=9 || jump.y<0 || jump.y >=9){
                return false;
            }
            if(board.getPlayerAtSquare(jump)!=nullptr){
                return false;
            }
            if(!graph.hasEdge(to,jump)){
                return false;
            }
            return true;
        }

        return true;
    }

    static bool canPlaceWall(const Board& board, const Wall& wall){
        Position pos = wall.getPosition();
        if (pos.x < 0 || pos.x >= 8 || pos.y < 0 || pos.y >= 8){
            return false;
        }

        //проверка пересечения и наложения стен
        for (const Wall& existing : board.getWalls()){
            Position ePos = existing.getPosition();

            //крест накрест
            if (ePos.x == pos.x && ePos.y == pos.y){
                return false;
            }

            //наложение
            if (existing.getOrientation() == wall.getOrientation()){
                if (wall.getOrientation() == Orientation::Horizontal){
                    if (ePos.y == pos.y && std::abs(ePos.x - pos.x) <= 1){
                        return false;
                    }
                }
                else{
                    if (ePos.x == pos.x && std::abs(ePos.y - pos.y) <= 1){
                        return false;
                    }
                }
            }
        }

        Board fb(board);
        fb.AddWall(wall);

        for (int i = 1; i <= 2; i++){
            const Player& p = fb.getPlayer(i);
            if (!pathExists(fb.getGraph(), p.getPosition(), p.getGoal())){
                return false;
            }
        }
        return true;
    }
};
void Rules_test(){
    try{
        Graph g;
        if(!Rules::pathExists(g,Position(0,0),8)){
            std::cout<<"1: ";
            throw ExceptionNoPath();
        }
        Wall w(Position(0, 0), Orientation::Horizontal);
        g.applyWall(w);
        if (!Rules::pathExists(g, Position(0,0),8)) {
            std::cout<<"2: ";
            throw ExceptionNoPath();
        }
        Wall w1(Position(2, 1), Orientation::Horizontal);
        Wall w2(Position(4, 4), Orientation::Vertical);
        g.applyWall(w1);
        g.applyWall(w2);
        if (!Rules::pathExists(g, Position(0,0),8)) {
            std::cout<<"3: ";
            throw ExceptionNoPath();
        }
        
    

        Board b;
        b.getPlayer(2).movePosition(Position(4, 1));
        const Player& p1=b.getPlayer(1);
        if(!Rules::canMove(b,b.getGraph(),p1,Position(4,1))){
            std::cout<<"4: ";
            throw ExceptionNoPath();
        }
        Wall wJump(Position(4,1),Orientation::Horizontal);
        b.AddWall(wJump);
        if(Rules::canMove(b,b.getGraph(),p1,Position(4,1))){
            throw ExceptionWallCollision();
        }
        std::cout << "Rules: OK" <<std::endl;
    }
    catch(const Exception& e){
        std::cout<< e.error()<<std::endl;
    }

}
#endif