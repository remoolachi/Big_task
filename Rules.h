#ifndef RULES_H
#define RULES_H
#include "Graph.h"
#include "Board.h"
#include "Player.h"
#include "Position.h"
#define INF 1e6

class Rules{
public:
    static int pathLength(const Graph& graph,const Position& start, int goal);
    static bool pathExists(const Graph& graph,const Position& start, int goal);

    static bool canMove(const Board& board, const Graph& graph, const Player& player, Position to);

    static bool canPlaceWall(const Board& board, const Wall& wall);
};

#endif