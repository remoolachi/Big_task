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

    Wall(Position pos, Orientation orient);

    Position getPosition()const;
    Orientation getOrientation()const;

};
#endif