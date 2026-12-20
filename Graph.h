#ifndef GRAPH_H
#define GRAPH_H
#include "Position.h"
#include "Wall.h"
#include "Exception.h"
#include "Direction.h"
#include <iostream>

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
                    edges[x][y][direction]=true;
                }
            }
        }
    }
    
    bool hasEdge(const Position& from, const Position& to) const {
        if(!from.isNeighbor(to)){
            return false;
        }
        int dx = to.x - from.x;
        int dy = to.y - from.y;
        //вверх
        if(dx == 0 && dy == 1){
            return edges[from.x][from.y][UP];
        }
        //вниз
        if(dx == 0 && dy == -1){
            return edges[from.x][from.y][DOWN];
        }
        //влево
        if(dx == -1 && dy == 0){
            return edges[from.x][from.y][LEFT];
        }
        //вправо
        if(dx == 1 && dy == 0){
            return edges[from.x][from.y][RIGHT];
        }
        return false;
    }
    
    void removeEdge(const Position& from, const Position& to){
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
};
void Graph_test(){
    try{
        Graph g;
        Position a(0,0);
        Position b(0,1);

        if(!g.hasEdge(a,b)){
            std::cout<<"1: ";
            throw ExceptionNoPath();
        }
        g.removeEdge(a,b);
        if (g.hasEdge(a,b)){
            std::cout<<"2: ";
            throw ExceptionNoPath();
        }
//установка стенки
        Graph g2;
        Wall w(Position(0,0), Orientation::Horizontal);
        g2.applyWall(w);
        if (g2.hasEdge(Position(0,0), Position(0,1))) {
            std::cout<<"1: ";
            throw ExceptionInvalidWall();
        }
        if (g2.hasEdge(Position(1,0), Position(1,1))) {
            std::cout<<"2: ";
            throw ExceptionInvalidWall();
        }
        if (!g2.hasEdge(Position(0, 0), Position(1, 0))) {
            std::cout<<"3: ";
            throw ExceptionInvalidWall();
            
        }
        std::cout << "Graph: OK" <<std::endl;

    }
    catch(const Exception& e){
        std::cout<< e.error() <<std::endl;
    }
}
#endif