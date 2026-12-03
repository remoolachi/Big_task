#ifndef POSITION_H
#define POSITION_H
#include <cmath>
class Position{
public:
    int x,y;
    Position(){
        x=0;
        y=0;
    }
    Position(int newX, int newY){
        x=newX;
        y=newY;
    }
    bool isEqual(const Position& other)const{
        return x==other.x && y==other.y;
    }
//Если разница меньше или равна одной клетке
    bool isNeighbor(const Position& other)const{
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
};
#endif