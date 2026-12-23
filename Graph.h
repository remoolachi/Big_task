#ifndef GRAPH_H
#define GRAPH_H
#include "Position.h"
#include "Wall.h"

class Graph{
    static const int size=9;
    bool edges[size][size][4];
public:
    Graph();

    void init();
    bool hasEdge(const Position& from, const Position& to) const;
    
    void removeEdge(const Position& from, const Position& to);
    void applyWall(const Wall& wall);
};
#endif