#include "Rules.h"
#include <queue>
#include <cmath>

int Rules::pathLength(const Graph& graph,const Position& start, int goal){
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
bool Rules::pathExists(const Graph& graph,const Position& start, int goal){
    return pathLength(graph,start,goal)!=INF;
}

bool Rules::canMove(const Board& board, const Graph& graph, const Player& player, Position to){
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

bool Rules::canPlaceWall(const Board& board, const Wall& wall){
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

