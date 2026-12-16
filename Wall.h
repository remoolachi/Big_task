#ifndef WALL_H
#define WALL_H
#include "Position.h"

enum class Orientation{
    Horizontal,
    Vertical
};

class Wall{
    private:

        Position position;
        Orientation orientation;

    public:

        Wall(Position pos, Orientation orient){
            position = pos;
            orientation = orient;
        }

        Position getPosition()const{
            return position;
        }
        Orientation getOrientation()const{
            return orientation;
        }

};
#endif