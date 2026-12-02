#include <vector>

//ну или как они будут называться хз
#include "Player.h"
#include "Wall.h"
#include "Graph.h"

class Board {
    private:
        static const int SIZE = 9;

        Player players[2];
        Graph graph;

        std::vector<Wall> walls;

    public:
        Board();
        void initialize();

        Player& getPlayer(int playerId);

        Graph& getGraph();
        Graph& getGraph();

        std::vector<Wall>& getWalls();

        void AddWall(const Wall& wall);
        void MovePlayer(int playerId, Position newPosition);

        bool GetWall(Position from, Position to) const;
};