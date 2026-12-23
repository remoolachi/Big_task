#include "Position.h"

#include <cmath>

Position::Position(){
    x=0;
    y=0;
}
Position::Position(int newX, int newY){
    x=newX;
    y=newY;
}
bool Position::isEqual(const Position& other)const{
    return x==other.x && y==other.y;
}

bool Position::isNeighbor(const Position& other)const{
    int dx= abs(x-other.x);
    int dy= abs(y-other.y);
    if(dx==0 && dy==1){
        return true;
    }
    if(dy==0 && dx==1){
        return true;
    }
    return false;
}
