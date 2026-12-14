#ifndef EVENT_H
#define EVENT_H

#include "Position.h"
#include "Wall.h"

class Event{
    public:
        virtual ~Event() = default;
};

class WallEvent : public Event{
public:
    Position pos;
    Orientation orient;

    WallEvent(Position p, Orientation o) : pos(p), orient(o) {}
};

class StepEvent : public Event{
public:
    int direction;   //0 -вверх, 1-вниз, 2-влево, 3-вправо
    StepEvent(int dir) : direction(dir) {}
};

#endif