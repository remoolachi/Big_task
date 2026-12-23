#include "Wall.h"

Wall::Wall(Position pos, Orientation orient){
    position = pos;
    orientation = orient;
}
Position Wall::getPosition()const{
    return position;
}
Orientation Wall::getOrientation()const{
    return orientation;
}

