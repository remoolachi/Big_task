#include "Position.h"
#include "Wall.h"
class Graph{
    static const int size=9;
    bool edges[size][size][4];
public:
    Graph(){
        init();
    }
    void init(){
        for(int x=0;x<size;x++){
            for(int y=0; y<size; y++){
                for(int direction=0;direction<4;direction++){
                    edges[x][y][direction];
                }
            }
        }
    }
    bool hasEdge(const Position& from, const Position& to)const{
        if(!from.isNeighbor(to)){
            return false;
        }
        int dx= to.x - from.x;
        int dy=to.y-from.y;

        if(dx==0 && dy==-1){
            return edges[from.x][from.y][0];
        }
        if(dx==0 && dy==1){
            return edges[from.x][from.y][1];
        }
        if(dx==-1 && dy==0){
            return edges[from.x][from.y][2];
        }
        if(dx==1 && dy==0){
            return edges[from.x][from.y][3];
        }
        return false;
    }
    
    void removeEdge(const Position& from, const Position& to){
        int dx= to.x - from.x;
        int dy=to.y-from.y;

        if(dx==0 && dy==-1){
            edges[from.x][from.y][0] = false;
            edges[to.x][to.y][1] = false;
        }
        if(dx==0 && dy==1){
            edges[from.x][from.y][1]=false;
            edges[to.x][to.y][0] = false;
        }
        if(dx==-1 && dy==0){
            edges[from.x][from.y][2]=false;
            edges[to.x][to.y][3] = false;
        }
        if(dx==1 && dy==0){
            edges[from.x][from.y][3] = false;
            edges[to.x][to.y][2] = false;
        }
    }
    void applyWall(const Wall& wall){
        Position pos = wall.getPosition();
        Orientation orient = wall.getOrientation();
        if(orient==Orientation::Horizontal){
            removeEdge(Position(pos.x,pos.y),Position(pos.x,pos.y+1));
            removeEdge(Position(pos.x+1,pos.y),Position(pos.x+1,pos.y+1));
        }
//Вертикальная
        else{
            removeEdge(Position(pos.x,pos.y),Position(pos.x+1,pos.y));
            removeEdge(Position(pos.x,pos.y+1),Position(pos.x+1,pos.y+1));
        }
    }
    bool pathExists(const Position& start)const{}
};