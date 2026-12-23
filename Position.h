#ifndef POSITION_H
#define POSITION_H

class Position{
public:
    int x,y;
    Position();
    Position(int newX, int newY);

    bool isEqual(const Position& other)const;
    bool isNeighbor(const Position& other)const;
};
#endif