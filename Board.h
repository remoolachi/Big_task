#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include "Position.h"
#include "Player.h"
#include "Wall.h"
#include "Exception.h"
#include "Graph.h"

class Board {
    private:
        static const int SIZE = 9; //размер борда

        Player players[2];
        Graph graph;
        std::vector<Wall> walls;
        int currentPlayer;

    public:
        Board();
        void initialize();

        Player& getPlayer(int playerId);

        Graph& getGraph();

        std::vector<Wall>& getWalls();

        void AddWall(const Wall& wall);
        void MovePlayer(int playerId, Position newPosition);

        bool GetWall(Position from, Position to) const;
};


#endif
