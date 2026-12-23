#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include "Position.h"
#include "Player.h"
#include "Wall.h"
#include "Graph.h"

class Board {
    private:
        static const int SIZE = 9;
        Player players[2];
        Graph graph;
        std::vector<Wall> walls;
        int currentPlayer;

    public:

        Board();

        Player& getPlayer(int playerId);
        const Player& getPlayer(int playerId) const;

        Graph& getGraph();
        const Graph& getGraph() const;

        std::vector<Wall>& getWalls();
        const std::vector<Wall>& getWalls() const;

        Player& getCurrentPlayer();
        const Player& getCurrentPlayer() const;

        int currentIndex() const;

        void AddWall(const Wall& wall);

        void SwitchPlayer();

        void MovePlayer(int playerId, Position newPosition);

        bool GetWall(Position from, Position to) const;

        const Player* getPlayerAtSquare(Position pos) const;
};

#endif
