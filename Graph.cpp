#include "Graph.h"
#include "Position.h"
#include "Wall.h"
#include "Direction.h"

Graph::Graph(){
    init();
}
void Graph::init(){
    for(int x=0;x<size;x++){
        for(int y=0; y<size; y++){
            for(int direction=0;direction<4;direction++){
                edges[x][y][direction]=true;
            }
        }
    }
}

bool Graph::hasEdge(const Position& from, const Position& to) const {
    if(!from.isNeighbor(to)){
        return false;
    }
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    if(dx == 0 && dy == 1){
        return edges[from.x][from.y][UP];
    }
    if(dx == 0 && dy == -1){
        return edges[from.x][from.y][DOWN];
    }
    if(dx == -1 && dy == 0){
        return edges[from.x][from.y][LEFT];
    }
    if(dx == 1 && dy == 0){
        return edges[from.x][from.y][RIGHT];
    }
    return false;
}

void Graph::removeEdge(const Position& from, const Position& to){
    int dx = to.x - from.x;
    int dy = to.y - from.y;

    if(dx == 0 && dy == 1){
        edges[from.x][from.y][UP] = false;
        edges[to.x][to.y][DOWN] = false;
    }
    if(dx == 0 && dy == -1){
        edges[from.x][from.y][DOWN] = false;
        edges[to.x][to.y][UP] = false;
    }
    if(dx == -1 && dy == 0){
        edges[from.x][from.y][LEFT] = false;
        edges[to.x][to.y][RIGHT] = false;
    }
    if(dx == 1 && dy == 0){
        edges[from.x][from.y][RIGHT] = false;
        edges[to.x][to.y][LEFT] = false;
    }
}
void Graph::applyWall(const Wall& wall){
    Position pos = wall.getPosition();
    Orientation orient = wall.getOrientation();
    if(orient==Orientation::Horizontal){
        removeEdge(Position(pos.x,pos.y),Position(pos.x,pos.y+1));
        removeEdge(Position(pos.x+1,pos.y),Position(pos.x+1,pos.y+1));
    }
    else{
        removeEdge(Position(pos.x,pos.y),Position(pos.x+1,pos.y));
        removeEdge(Position(pos.x,pos.y+1),Position(pos.x+1,pos.y+1));
    }
}
